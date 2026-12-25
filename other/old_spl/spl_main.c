/* =============================================================================
 * VaultOS SPL - spl_main.c (リンカスクリプト連携・最強スリム版)
 * ============================================================================= */
#include "starfive_ddr_reg.h"

#define REG_4G_MASK             (1U << 28)

/* PHY設定用の配列（ddrphy_start.o 側にあるためexternで受ける） */
extern struct ddr_reg_cfg ddr4_start_cfg[];

/* リンカスクリプトから提供されるメモリ境界シンボル */
extern char _text_start[];
extern char _spl_bin_end[];
extern char _stack_pointer[];
extern char _bss_start[];
extern char _bss_end[];

/* SDカード制御（後半ステージ）の関数宣言 */
void sdhci_main_stage2(void);

/* =========================================================================
 * 🛡️ DDR4 制御レジスタ配列（グローバル配置 ＆ 聖域セクション化）
 * attributeで「.keep_csr」セクションに配置し、リンカスクリプトのKEEPで生存させます。
 * ========================================================================= */
const volatile struct ddr_reg_cfg ddr4_csr_cfg[] __attribute__((section(".keep_csr"))) = {
    {0x0,   0x0,    0x00000405, 0x11000002},
    {0xf00, 0x0,    0x40000010, 0x91000002},
    {0xf04, 0x0,    0x04800001, 0x91000002},
    {0xf10, 0x0,    0x00400000, 0x91000002},
    {0xf14, 0x0,    0x043fffff, 0x91000002},
    /* {0xf18, 0x0, 0x00000000, 0x91000002} <-- 無駄な0書き込み行はカット */
    {0xf30, 0x0,    0x1f001041, 0x91000002},
    {0x110, 0x0,    0xc0000001, 0x91000002},
    {0x114, 0x0,    0x000c000c, 0x91000002},
    // {0x118, 0x0,    0x00000300, 0x91000002},
    {0x130, 0x0,    0x00000330, 0x91000002},
    {0x140, 0x0,    0x060604aa, 0x91000002},
    {0x144, 0x0,    0x00001818, 0x91000002},
    {0x150, 0x0,    0x00200020, 0x91000002},
    {0x154, 0x0,    0x00000a0a, 0x91000002},
    {0x180, 0x0,    0x03000403, 0x91000002},
    {0x184, 0x0,    0x01020101, 0x91000002},
    {0x188, 0x0,    0x00000103, 0x91000002},
    {0x4,   0x0,    0x30030031, 0x11000002},
    {0xc,   0x0,    0x00000002, 0x11000002},
    {0x4,   0x0,    0x300b0066, 0x11000002},
    {0xc,   0x0,    0x00000002, 0x11000002},
    {0x4,   0x0,    0x30160016, 0x11000002},
    {0xc,   0x0,    0x00000002, 0x11000002},
    {0x410, 0x0,    0x00101010, 0x11000002},
    {0, 0, 0, 0} /* 終端マーカー */
};

void spl_main(void) {
    volatile unsigned int *uart = (volatile unsigned int *)0x10000000;
    
    // ロード成功の合図
    *uart = 'K'; 

    // ブートROMに対して「完了した」という信号を出すために、
    // 0x08020000 付近の制御レジスタをクリア（あるいは特定の値を書き込み）してみる
    // これで「仕事が終わった」とROMに誤認させる作戦です
    *((volatile uint32_t *)0x08020000) = 0x0; 
    *uart = '?'; 
    // WDTは生きているので、WDTだけは叩き続ける
    volatile uint32_t *wdt_crr = (volatile uint32_t *)0x1307000C; 
    while (1) {
        *wdt_crr = 0x76;
    }

    //     /* =========================================================================
    //      * 🔌 DDRサブシステム 物理リセット・シーケンス
    //      * ========================================================================= */
    //     volatile uint32_t *reg_clk = (volatile uint32_t *)(JH7110_SYS_CRG + 0xAC);
    //     volatile uint32_t *reg_rst = (volatile uint32_t *)(JH7110_SYS_CRG + 0x20);

    //     *reg_clk = (*reg_clk & ~(0x3FU << 24));

    //     *(volatile uint32_t *)(JH7110_SYS_CRG + 0x14) |= (1U << 31); 
    //     for (volatile int w = 0; w < 500; w++);

    //     *reg_clk = (*reg_clk & ~(0x3FU << 24)) | (1U << 24);
    //     *(volatile uint32_t *)(JH7110_SYS_CRG + 0xB0) |= (1U << 31);

    //     uint32_t rst_mask = (1U << 27) | (1U << 28) | (1U << 29);
    //     *reg_rst |= rst_mask;
    //     for (volatile int w = 0; w < 50; w++);
    //     *reg_rst &= ~rst_mask;
    //     for (volatile int w = 0; w < 100; w++);

    //     /* =========================================================================
    //      * 1. ddr4_start_cfg (PHY設定) の流し込み
    //      * ========================================================================= */
    //     const struct ddr_reg_cfg *p = ddr4_start_cfg;
    //     while (p->offset || p->val) {
    //         if (!p->flag || (p->flag & REG_4G_MASK)) {
    //             uintptr_t addr = DDR_PHY_BASE + (p->offset << 2);
    //             if (p->flag & OFFSET_SEL) addr += 0x1000;

    //             uint32_t val = *(volatile uint32_t *)addr;
    //             if (p->flag & F_CLRSET)   val = (val & p->mask) | p->val;
    //             else if (p->flag & F_SET) val = p->val;
    //             else                      val += p->val;
                
    //             *(volatile uint32_t *)addr = val;
    //         }
    //         p++;
    //     }

    //     /* =========================================================================
    //      * 2. ddr4_csr_cfg (CTRL制御設定) の流し込み
    //      * ご質問の箇所です！「const volatile」の型を合わせて型エラーを防ぎます。
    //      * ========================================================================= */
    //     const volatile struct ddr_reg_cfg *p_csr = ddr4_csr_cfg; 
    //     while (p_csr->offset || p_csr->val) {
    //         if (!p_csr->flag || (p_csr->flag & REG_4G_MASK)) {
    //             uintptr_t addr = DDR_CTRL_BASE + p_csr->offset;
    //             uint32_t val = *(volatile uint32_t *)addr;

    //             if (p_csr->flag & F_CLRSET)   val = (val & p_csr->mask) | p_csr->val;
    //             else if (p_csr->flag & F_SET) val = p_csr->val;
    //             else                          val += p_csr->val;

    //             *(volatile uint32_t *)addr = val;
    //         }
    //         p_csr++;
    //     }

    //     /* 3. DDRの起動完了を待機 */
    //     while ((*(volatile uint32_t *)(DDR_CTRL_BASE + 0x518) & 0x2) != 0x2);
    //     *uart = 'D'; // DDR完全目覚め！

    //     /* =========================================================================
    //      * 運命のお引越し ＆ 次元上昇（SRAM ➔ DDR4メモリへの大ジャンプ）
    //      * ========================================================================= */        
    //     char *src = _text_start;
    //     char *dest = (char *)0x40000000;
    //     uint32_t bin_size = (uint32_t)(_spl_bin_end - _text_start);

    //     uint32_t *src32 = (uint32_t *)src;
    //     uint32_t *dest32 = (uint32_t *)dest;
    //     for (uint32_t i = 0; i < (bin_size + 3) / 4; i++) {
    //         dest32[i] = src32[i];
    //     }

    //     uint32_t *bss_s = (uint32_t *)(0x40000000 + ((uintptr_t)_bss_start - (uintptr_t)_text_start));
    //     uint32_t *bss_e = (uint32_t *)(0x40000000 + ((uintptr_t)_bss_end - (uintptr_t)_text_start));
    //     while (bss_s < bss_e) {
    //         *bss_s++ = 0;
    //     }

    //     *uart = 'J'; 

    //     uintptr_t ddr_jump_target = 0x40000000 + ((uintptr_t)sdhci_main_stage2 - (uintptr_t)_text_start);
    //     /* 💡 リンカシンボルを    }

    //使うのをやめ、ここで直接「DDRの4MBの末尾（0x403ffff8）」を指定する！ */
    //     uintptr_t new_sp = 0x40000000 + (4 * 1024 * 1024) - 8;

    //     __asm__ __volatile__ (
    //         "mv      sp, %0\n\t"
    //         "jr      %1\n\t"
    //         :
    //         : "r"(new_sp), "r"(ddr_jump_target)
    //         : "memory"
    //     );
    // }
}