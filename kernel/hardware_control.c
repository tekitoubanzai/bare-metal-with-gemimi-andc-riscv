/* hardware_control.c */
#include "hardware_map.h"
#include "uart.h"

//🛡️ 停止させるターゲットの配列
static const DeviceOffset kill_list[] __attribute__((section(".data"))) = {
    // USB、HDMIのデバイスも一旦とめておく
    USB_APBR, USB_UTMI_APBR,USB_AXIR,USB_IPMR, 
    USB_STBR, USB_APP125,USB_REFR,
    // U0_PCIE_MST0, kill不可
    // U0_PCIE_APBR,  kill不可
    U0_PCIE_TLR, 
    // U1_PCIE_MST0R,  kill不可
    // U1_PCIE_APBR,  kill不可
    U1_PCIE_TLR, 
    PCIE_01_SLV,

    // VIDEO_HDMI, VIDEO_MIPI, VIDEO_DEC_AXI,   
    // JPEG_AXI, CODAJ12_AXI, CODAJ12_CORE, CODAJ12_APB,JPG_ARB, JPG_MAIN,  
    WAVE511_AXI, WAVE511_BPU, WAVE511_VCE, WAVE511_APB, 
    WAVE420L_AXI, WAVE420L_BPU, WAVE420L_VCE, WAVE420L_APB,

    // 調整が必要なリスト（使用しないUARTポートを沈黙）
    // U1_UART_APB, U1_UART_CORE,
    // U2_UART_APB, U2_UART_CORE,
    // U3_UART_APB, U3_UART_CORE,
    // U4_UART_APB, U4_UART_CORE,
    // U5_UART_APB, U5_UART_CORE,

    // 以降はずっと止めておきたいリスト
    QSPI_AHB_RD, QSPI_AHB_RD2, QSPI_RS_RD, QSPI_RS_RD2,   // QSPI: 起動後は不要

    GMAC5_64AHB, GMAC5_64R, GMAC_REGIST, GMAC1_GTX, GMAC1_RMII,
    GMAC5_64PTP, GMAC5_64RXR, GMAC5_64RXI, GMAC5_64TXR, GMAC5_64TXI,
    GMAC1_GTXCR, GMAC0_GTXR, GMAC0_PTPR, GMAC_PHYR, GMAC0_GTXCR,
    U0_CAN_APBR, U0_CAN_TIMER, U0_CAN_CANR, U1_CAN_APBR, U1_CAN_TIMER, U1_CAN_CANR,
    PWN_APB, WDT_APBR, WDT_REGIST,

    TEMP_SENS_APB, TEMP_SENS,
    U0_SPI_APB, U1_SPI_APB, U2_SPI_APB, U3_SPI_APB, U4_SPI_APB, U5_SPI_APB, U6_SPI_APB,
    U0_I2C_APB, U1_I2C_APB, U2_I2C_APB, U3_I2C_APB, U4_I2C_APB, U5_I2C_APB, U6_I2C_APB,

    PWMDAC_APB, PWMDAC_CORE, SPDIF_APB, SPDIF_CORE,
    U0_I2S_TXAPB, U0_I2S_0BCLK, U0_I2S_TX0, U0_I2S_0LRCK, U0_I2S_BCLK, U0_I2S_BCLKN, U0_I2S_LRCK,
    I2S_TX_APB, I2S_TX1_BCLKR, I2S_TX1_BCLKI, I2S_TX1_BCLK, U1_I2S_BCLKR, U1_I2S_BCLKN, U1_I2S_LRCK,
    I2S_APB, I2S_BCLKMR, I2S_BCLKMI, I2S_LRCK, I2S_BCLKR, I2S_BCLKNR, I2S_LRCKR,
    PDM_DMIC, PDM_APBR, TDM_AHBR, TDM_APBR, TDM_INTR, TDM_REGST, TDM_NEGREGST
    };

// 要塞OSが管理する動的制御用のホワイトリスト
static SystemComponent secure_board[COMPONENT_MAX_COUNT] = {
    {"USB",        USB_APBR,      1},
    {"HDMI",       VIDEO_HDMI,    1},
    {"I2C",        U0_I2C_APB,    1},
    {"SPI",        QSPI_AHB_RD,   1},
    {"AllocTest",  0,             1}, // 0 はソフトウェア関数の目印
    {"GMAC_Net",   0,             0}, // 🔴 初期状態でSHUTDOWN
    {"Bluetooth",  0,             0}  // 🔴 初期状態でSHUTDOWN
};

SystemComponent* get_secure_board(void) {
    return secure_board;
}

int get_secure_board_count(void) {
    return COMPONENT_MAX_COUNT;
}

/**
 * @brief 🚀 起動時最速のタイミングで、不要なペリフェラルの物理クロックを一斉に全遮断する
 */
void power_off_unused_peripherals(void) {
     unsigned long mstatus;

    int num_devs = sizeof(kill_list) / sizeof(kill_list[0]);
    for (int i = 0; i < num_devs; i++) {
         unsigned int addr = SYSCRG_BASE + kill_list[i];
         volatile unsigned int *reg = (unsigned int *)(unsigned long)addr;
         *reg &= ~(1U << 31); // クロック有効ビット（ビット31）を落として物理沈黙させる
        }

 }

/**
 * @brief 指定されたインデックスのコンポーネントを動的に安全無効化する（後ほどコンソールから叩く用）
 */
void disable_component_by_index(int index) {
    if (index < 0 || index >= COMPONENT_MAX_COUNT) return;
    if (secure_board[index].enabled == 0) return;

    secure_board[index].enabled = 0;

    if (secure_board[index].reg_offset != 0) {
        unsigned long mstatus;

        unsigned int addr = SYSCRG_BASE + secure_board[index].reg_offset;
        volatile unsigned int *reg = (unsigned int *)(unsigned long)addr;
        
        *reg &= ~(1U << 31);

    }
}