#include "common.h"

/* =========================================================================
 *  1. ベースアドレス・レジスタ定義
 * ========================================================================= */
#define FB_0_ADDR                   0x50200000ULL  /* フレームバッファ先頭 */

#define DC8200_AHB0_BASE            0x0029400000ULL
#define HDMITX_BASE                 0x0029590000ULL
#define VOUT_CRG_BASE               0x00295C0000ULL

/* --- VOUT_CRG クロックゲート & 分周オフセット --- */
#define VOUT_CRG_CLK_DC8200_PIX0    0x04
#define VOUT_CRG_CLK_AXI            0x10
#define VOUT_CRG_CLK_CORE           0x14
#define VOUT_CRG_CLK_AHB            0x18
#define VOUT_CRG_CLK_PIX0           0x1C  /* hdmitx0_pixelclk */

/* --- DC8200 レジスタオフセット --- */
#define DC8200_REG_COMMIT           (DC8200_AHB0_BASE + 0x0004)
#define DC8200_LAYER0_ENABLE        (DC8200_AHB0_BASE + 0x0020)
#define DC8200_LAYER0_CONFIG        (DC8200_AHB0_BASE + 0x0024)
#define DC8200_LAYER0_STRIDE        (DC8200_AHB0_BASE + 0x0028)
#define DC8200_LAYER0_ADDR          (DC8200_AHB0_BASE + 0x002C)
#define DC8200_LAYER0_SIZE          (DC8200_AHB0_BASE + 0x0030)

#define DC8200_PANEL0_CTRL          (DC8200_AHB0_BASE + 0x00E0)
#define DC8200_PANEL0_PANEL_SIZE    (DC8200_AHB0_BASE + 0x00F0)
#define DC8200_PANEL0_HTIMING_0     (DC8200_AHB0_BASE + 0x00F4)
#define DC8200_PANEL0_HTIMING_1     (DC8200_AHB0_BASE + 0x00F8)
#define DC8200_PANEL0_VTIMING_0     (DC8200_AHB0_BASE + 0x0100)
#define DC8200_PANEL0_VTIMING_1     (DC8200_AHB0_BASE + 0x0104)

#define REG32(addr)                 (*(volatile uint32_t *)(uintptr_t)(addr))

/* =========================================================================
 *  2. クロック設定処理 (VOUT_CRG)
 * ========================================================================= */

/**
 * @brief 25.2MHz帯のピクセルクロック設定およびバス・コアクロックの供給
 * @param div_val 親クロックに応じた分周比 (分周レジスタの仕様に合わせて調整)
 */
void vout_clock_setup_vga(uint32_t div_val) {
    /* 1. システム/バス用クロック有効化 (AXI, CORE, AHB) */
    REG32(VOUT_CRG_BASE + VOUT_CRG_CLK_AXI)  |= (1U << 31);
    REG32(VOUT_CRG_BASE + VOUT_CRG_CLK_CORE) |= (1U << 31);
    REG32(VOUT_CRG_BASE + VOUT_CRG_CLK_AHB)  |= (1U << 31);

    /* 2. HDMI TX ピクセルクロック (25.2MHz) の分周比設定と有効化 */
    uint32_t reg_pix = REG32(VOUT_CRG_BASE + VOUT_CRG_CLK_PIX0);
    reg_pix &= ~(0xFFU << 0);       /* 低位分周ビットのクリア */
    reg_pix |= (div_val & 0xFFU);   /* 分周比の適用 */
    reg_pix |= (1U << 31);          /* クロックゲート ENABLE */
    REG32(VOUT_CRG_BASE + VOUT_CRG_CLK_PIX0) = reg_pix;

    /* 3. DC8200 側のピクセルクロック同期設定 */
    uint32_t reg_dc_pix = REG32(VOUT_CRG_BASE + VOUT_CRG_CLK_DC8200_PIX0);
    reg_dc_pix &= ~(0xFFU << 0);
    reg_dc_pix |= (div_val & 0xFFU);
    reg_dc_pix |= (1U << 31);
    REG32(VOUT_CRG_BASE + VOUT_CRG_CLK_DC8200_PIX0) = reg_dc_pix;
}

/* =========================================================================
 *  3. ディスプレイコントローラ (DC8200) 設定処理
 * ========================================================================= */

/**
 * @brief 640x480 @ 60Hz タイミング生成レジスタの設定
 */
static void dc8200_set_vga_timing(void) {
    /* 有効画面サイズ (640 x 480) */
    REG32(DC8200_PANEL0_PANEL_SIZE) = (480U << 16) | 640U;

    /* 水平タイミング: HSyncWidth=96, HFrontPorch=16, HTotal=800, HBackPorch=48 */
    REG32(DC8200_PANEL0_HTIMING_0) = (96U << 16) | 16U;
    REG32(DC8200_PANEL0_HTIMING_1) = (800U << 16) | 48U;

    /* 垂直タイミング: VSyncWidth=2, VFrontPorch=10, VTotal=525, VBackPorch=33 */
    REG32(DC8200_PANEL0_VTIMING_0) = (2U << 16) | 10U;
    REG32(DC8200_PANEL0_VTIMING_1) = (525U << 16) | 33U;
}

/**
 * @brief Layer 0 (0x5020_0000) DMAバッファの割り当て
 */
static void dc8200_set_layer0_vga(void) {
    /* メモリフレームバッファのアドレス設定 */
    REG32(DC8200_LAYER0_ADDR) = (uint32_t)FB_0_ADDR;

    /* ストライド (640 px * 4 bytes/px = 2560 bytes) */
    REG32(DC8200_LAYER0_STRIDE) = 640U * 4U;

    /* レイヤー描画エリアサイズ */
    REG32(DC8200_LAYER0_SIZE) = (480U << 16) | 640U;

    /* カラーフォーマット: ARGB8888 (0x05) */
    REG32(DC8200_LAYER0_CONFIG) = 0x05U;
}

/* =========================================================================
 *  4. 一括初期化メイン関数
 * ========================================================================= */

/**
 * @brief VGA 640x480@60Hz 出力用 完全初期化関数
 * @param clock_divider 25.2MHzを得るためのVOUT_CRG分周設定値
 */
void display_init_vga_complete(uint32_t clock_divider) {
    /* 1. クロック供給とピクセルクロック(25.2MHz)の有効化 */
    vout_clock_setup_vga(clock_divider);

    /* 2. DC8200 タイミングおよびDMAレイヤー構成 */
    dc8200_set_vga_timing();
    dc8200_set_layer0_vga();

    /* 3. 出力パイプラインとレイヤーの有効化 */
    REG32(DC8200_LAYER0_ENABLE) |= 0x1U;
    REG32(DC8200_PANEL0_CTRL)   |= 0x1U;

    /* 4. レジスタ変更内容をコミット (VSync同期反映) */
    REG32(DC8200_REG_COMMIT) = 0x1U;
}