/*hardware_map.h*/

#ifndef HARDWARE_MAP_H
#define HARDWARE_MAP_H

// ベースアドレスの定義
#define SYSCRG_BASE 0x13020000

// デバイスのリストを列挙子で作成
typedef enum {
    //USB、HDMIのデバイスも一旦とめておく
    //実装できるようになったら解除する

    //Technical Reference Manual P225~
    USB_APBR      = 0x004, //Table 2-249 Clock USB APB Register Description
    USB_UTMI_APBR = 0x008, //Table 2-250 Clock USB UTMI APB Register Description
    USB_AXIR      = 0x00c, //Table 2-251 Clock USB AXI Register Description
    USB_IPMR      = 0x010, //Table 2-252 Clock USB IPM Register Description
    USB_STBR      = 0x014, //Table 2-253 Clock USB STB Register Description
    USB_APP125    = 0x018, //Table 2-254 Clock USB APP 125 Register Description
    USB_REFR      = 0x01c, //Table 2-255 Clock USB Reference Clock Register Description
    U0_PCIE_MST0  = 0x020, //Table 2-256 U0 Clock PCIe AXI MST 0 Register Description
    U0_PCIE_APBR  = 0x024, //Table 2-257 U0 Clock PCIe APB Register Description
    U0_PCIE_TLR   = 0x028, //Table 2-258 U0 Clock PCIe TL Register Description
    U1_PCIE_MST0R = 0x02c, //Table 2-259 U1 Clock PCIe AXI MST 0 Register Description
    U1_PCIE_APBR  = 0x030, //Table 2-260 U1 Clock PCIe APB Register Description
    U1_PCIE_TLR   = 0x034, //Table 2-261 U1 Clock PCIe TL Register Description
    PCIE_01_SLV   = 0x038, //Table 2-262 Clock PCIe 01 SLV DEC Main Register Description

    //Technical Reference Manual P156~
    VIDEO_HDMI    = 0x0fc, //Table 2-113 Clock Video Output HDMI TX0 MCLK Register Description
    VIDEO_MIPI    = 0x100, //Table 2-114 Clock Video Output MIPI PHY Reference Register Description
    JPEG_AXI      = 0x104, //Table 2-115 Clock JPEG Codec AXI Register Description
    CODAJ12_AXI   = 0x108, //Table 2-116 CODAJ12 Clock AXI Register Description
    CODAJ12_CORE  = 0x10c, //Table 2-117 CODAJ12 Clock Core Register Description
    CODAJ12_APB   = 0x110, //Table 2-118 CODAJ12 Clock APB Register Description
    VIDEO_DEC_AXI = 0x114, //Table 2-119 Clock Video Decoder AXI Register Description
    WAVE511_AXI   = 0x118, //Table 2-120 Clock WAVE511 AXI Register Description
    WAVE511_BPU   = 0x11c, //Table 2-121 Clock WAVE511 BPU Register Description
    WAVE511_VCE   = 0x120, //Table 2-122 Clock WAVE511 VCE Register Description
    WAVE511_APB   = 0x124, //Table 2-123 Clock WAVE511 APB Register Description
    JPG_ARB       = 0x128, //Table 2-124 Clock Video Decoder JPG ARB Register Description
    JPG_MAIN      = 0x12c, //Table 2-125 Clock Video Decoder JPG Main Register Description
    WAVE420L_AXI  = 0x138, //Table 2-128 Clock WAVE420L AXI Register Description
    WAVE420L_BPU  = 0x13c, //Table 2-129 Clock WAVE420L BPU Register Description
    WAVE420L_VCE  = 0x140, //Table 2-130 Clock WAVE420L VCE Register Description
    WAVE420L_APB  = 0x144, //Table 2-131 Clock WAVE420L APB Register Description

    //--------------------------------------------
    //調整が必要なリスト

    //Technical Reference Manual P187~
    // U1_UART_APB   = 0x24c, //Table 2-197 U1 Clock UART APB Register Description
    // U1_UART_CORE  = 0x250, //Table 2-198 U1 Clock UART Core Register Description
    // U2_UART_APB   = 0x254, //Table 2-199 U2 Clock UART APB Register Description
    // U2_UART_CORE  = 0x258, //Table 2-200 U2 Clock UART Core Register Description
    // U3_UART_APB   = 0x25c, //Table 2-201 U3 Clock UART APB Register Description
    // U3_UART_CORE  = 0x260, //Table 2-202 U3 Clock UART Core Register Description
    // U4_UART_APB   = 0x264, //Table 2-203 U4 Clock UART APB Register Description
    // U4_UART_CORE  = 0x268, //Table 2-204 U4 Clock UART Core Register Description
    // U5_UART_APB   = 0x26c, //Table 2-205 U5 Clock UART APB Register Description
    // U5_UART_CORE  = 0x270, //Table 2-206 U5 Clock UART Core Register Description

    //--------------------------------------------
    //以降はずっと止めておきたいリスト

    //QPSI:ローダー。起動後は不要
    QSPI_AHB_RD   = 0x15c, //Table 2-137 QSPI Clock AHB Register Description
    QSPI_AHB_RD2  = 0x160, //Table 2-138 QSPI Clock APB Register Description
    QSPI_RS_RD    = 0x164, //Table 2-139 Clock QSPI Reference Source Register Description
    QSPI_RS_RD2   = 0x168, //Table 2-140 QSPI Clock Reference Register Description

    
    //Technical Reference Manual P168~
    GMAC5_64AHB   = 0x184, //Table 2-147 Clock GMAC 5 AXI 64 AHB Register Description
    GMAC5_64R     = 0x188, //Table 2-148 Clock GMAC 5 AXI 64 AXI Register Description
    GMAC_REGIST   = 0x18c, //Table 2-149 Clock GMAC Source Register Description
    GMAC1_GTX     = 0x190, //Table 2-150 Clock GMAC 1 GTX Register Description
    GMAC1_RMII    = 0x194, //Table 2-151 Clock GMAC 1 RMII RTX Register Description
    GMAC5_64PTP   = 0x198, //Table 2-152 Clock GMAC 5 AXI 64 PTP Register Description
    GMAC5_64RXR   = 0x19c, //Table 2-153 Clock GMAC 5 AXI 64 RX Register Description
    GMAC5_64RXI   = 0x1a0, //Table 2-154 Clock GMAC 5 AXI 64 RX Inverter Register Description
    GMAC5_64TXR   = 0x1a4, //Table 2-155 Clock GMAC 5 AXI 64 TX Register Description
    GMAC5_64TXI   = 0x1a8, //Table 2-156 Clock GMAC 5 AXI 64 TX Inverter Register Description
    GMAC1_GTXCR   = 0x1ac, //Table 2-157 Clock GMAC 1 GTXC Register Description
    GMAC0_GTXR    = 0x1b0, //Table 2-158 Clock GMAC 0 GTX Register Description
    GMAC0_PTPR    = 0x1b4, //Table 2-159 Clock GMAC 0 PTP Register Description
    GMAC_PHYR     = 0x1b8, //Table 2-160 Clock GMAC PHY Register Description
    GMAC0_GTXCR   = 0x1bc, //Table 2-161 Clock GMAC 0 GTXC Register Description
    U0_CAN_APBR   = 0x1cc, //Table 2-165 U0 Clock CAN Controller APB Register Description
    U0_CAN_TIMER  = 0x1d0, //Table 2-166 U0 Clock CAN Controller Timer Register Description
    U0_CAN_CANR   = 0x1d4, //Table 2-167 U0 Clock CAN Controller CAN Register Description
    U1_CAN_APBR   = 0x1d8, //Table 2-168 U1 Clock CAN Controller APB Register Description
    U1_CAN_TIMER  = 0x1dc, //Table 2-169 U1 Clock CAN Controller Timer Register Description
    U1_CAN_CANR   = 0x1e0, //Table 2-170 U1 Clock CAN Controller CAN Register Description
    PWN_APB       = 0x1e4, //Table 2-171 Clock PWM APB Register Description
    WDT_APBR      = 0x1e8, //Table 2-172 Clock WDT APB Register Description
    WDT_REGIST    = 0x1ec, //Table 2-173 Clock WDT Register Description

    //Technical Reference Manual P180~
    TEMP_SENS_APB = 0x204, // Table 2-179 Clock Temperature Sensor APB Register Description
    TEMP_SENS     = 0x208, // Table 2-180 Clock Temperature Sensor Register Description
    U0_SPI_APB    = 0x20c, // Table 2-181 U0 Clock SPI APB Register Description
    U1_SPI_APB    = 0x210, // Table 2-182 U1 Clock SPI APB Register Description
    U2_SPI_APB    = 0x214, // Table 2-183 U2 Clock SPI APB Register Description
    U3_SPI_APB    = 0x218, //Table 2-184 U3 Clock SPI APB Register Description
    U4_SPI_APB    = 0x21c, //Table 2-185 U4 Clock SPI APB Register Description
    U5_SPI_APB    = 0x220, //Table 2-186 U5 Clock SPI APB Register Description
    U6_SPI_APB    = 0x224, //Table 2-187 U6 Clock SPI APB Register Description
    U0_I2C_APB    = 0x228, //Table 2-188 U0 Clock I2C APB Register Description
    U1_I2C_APB    = 0x22c, //Table 2-189 U1 Clock I2C APB Register Description
    U2_I2C_APB    = 0x230, //Table 2-190 U2 Clock I2C APB Register Description
    U3_I2C_APB    = 0x234, //Table 2-191 U3 Clock I2C APB Register Description
    U4_I2C_APB    = 0x238, //Table 2-192 U4 Clock I2C APB Register Description
    U5_I2C_APB    = 0x23c, //Table 2-193 U5 Clock I2C APB Register Description
    U6_I2C_APB    = 0x240, //Table 2-194 U6 Clock I2C APB Register Description

    //Technical Reference Manual P190~
    PWMDAC_APB    = 0x274, //Table 2-207 Clock PWMDAC APB Register Description
    PWMDAC_CORE   = 0x278, //Table 2-208 Clock PWMDAC Core Register Description
    SPDIF_APB     = 0x27c, //Table 2-209 Clock SPDIF APB Register Description
    SPDIF_CORE    = 0x280, //Table 2-210 Clock SPDIF Core Register Description
    U0_I2S_TXAPB  = 0x284, //Table 2-211 U0 Clock I2S TX APB Register Description
    U0_I2S_0BCLK  = 0x288, //Table 2-212 U0 Clock I2S TX 0 BCLK MST Register Description
    U0_I2S_TX0    = 0x28c, //Table 2-213 U0 Clock I2S TX 0 BCLK MST Inverter Register Description
    U0_I2S_0LRCK  = 0x290, //Table 2-214 U0 Clock I2S TX 0 LRCK MST Register Description
    U0_I2S_BCLK   = 0x294, //Table 2-215 U0 Clock I2S TX BCLK Register Description
    U0_I2S_BCLKN  = 0x298, //Table 2-216 U0 Clock I2S TX BCLK Negative Register Description
    U0_I2S_LRCK   = 0x29c, //Table 2-217 U0 Clock I2S TX LRCK Register Description
    I2S_TX_APB    = 0x2a0, //Table 2-218 U1 Clock I2S TX APB Register Description
    I2S_TX1_BCLKR = 0x2a4, //Table 2-219 Clock I2S TX 1 BCLK MST Register Description
    I2S_TX1_BCLKI = 0x2a8, //Table 2-220 Clock I2S TX 1 BCLK MST Inverter Register Description
    I2S_TX1_BCLK  = 0x2ac, //Table 2-221 Clock I2S TX 1 BCLK MST Register Description
    U1_I2S_BCLKR  = 0x2b0, //Table 2-222 U1 Clock I2S TX BCLK Register Description
    U1_I2S_BCLKN  = 0x2b4, //Table 2-223 U1 Clock I2S TX BCLK Negative Register Description
    U1_I2S_LRCK   = 0x2b8, //Table 2-224 U1 Clock I2S TX LRCK Register Description
    I2S_APB       = 0x2bc, //Table 2-225 Clock I2S APB Register Description
    I2S_BCLKMR    = 0x2c0, //Table 2-226 Clock I2S BCLK MST Register Description
    I2S_BCLKMI    = 0x2c4, //Table 2-227 Clock I2S BCLK MST Inverter Register Description
    I2S_LRCK      = 0x2c8, //Table 2-228 Clock I2S LRCK MST Register Description
    I2S_BCLKR     = 0x2cc, //Table 2-229 Clock I2S BCLK Register Description
    I2S_BCLKNR    = 0x2d0, //Table 2-230 Clock I2S BCLK Negative Register Description
    I2S_LRCKR     = 0x2d4, //Table 2-231 Clock I2S LRCK Register Description
    PDM_DMIC      = 0x2d8, //Table 2-232 Clock PDM DMIC Register Description
    PDM_APBR      = 0x2dc, //Table 2-233 Clock PDM APB Register Description
    TDM_AHBR      = 0x2e0, //Table 2-234 Clock TDM AHB Register Description
    TDM_APBR      = 0x2e4, //Table 2-235 Clock TDM APB Register Description
    TDM_INTR      = 0x2e8, //Table 2-236 Clock TDM Internal Register Description
    TDM_REGST     = 0x2ec,//Table 2-237 Clock TDM Register Description
    TDM_NEGREGST  = 0x2f0, //Table 2-238 Clock TDM Negative Register Description

} DeviceOffset;

// 停止処理の関数宣言
void power_off_unused_peripherals(void);

// 💡 【新規追加】実機のBootloaderが眠る QSPI Flash の物理メモリマップ領域
#define QSPI_FLASH_BASE_ADDR 0x20000000UL
#define QSPI_FLASH_SIZE      0x01000000UL // 🛡️ 256MBから64MB分へギュッと凝縮（巻き込み防止）

void finalize_boot_pmp_protection(void) ;
void power_off_unused_peripherals(void) ;

void enable_wx_memory_protection(void) ;
void finalize_kernel_vault_protection(void);


//周辺機器をシェル側で停止させるためのもの
/* ─── hardware_map.h の末尾（#endif の直前）に上書き・追加 ─── */

#define COMPONENT_NAME_MAX 24
#define COMPONENT_MAX_COUNT 7  // 💡 要素数を 7 に拡張

// 🧱 システムコンポーネント管理構造体
typedef struct {
    char name[COMPONENT_NAME_MAX]; // 識別名
    unsigned int reg_offset;       // SYSCRGベースからのオフセット (0ならソフトウェア)
    volatile int enabled;          // 1: 稼働中, 0: 完全停止
} SystemComponent;

// 外部窓口関数
SystemComponent* get_secure_board(void);
int get_secure_board_count(void);
void disable_component_by_index(int index);
void setup_pmp_syscrg_slot(void); // 💡 新規：SYSCRGの安全な枠を設定する関数

#endif