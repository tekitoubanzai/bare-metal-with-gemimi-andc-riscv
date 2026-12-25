/* =============================================================================
 * VaultOS SPL - sdhci_stage2.c (2階：DDR展開専用・SDカード完全駆動版)
 * ============================================================================= */
#include <stdint.h>

#define JH7110_SDHCI_BASE       0x16020000

void my_delay_us(uint32_t us) {
    for (volatile uint32_t i = 0; i < us * 10; i++);
}

void sdhci_init_hw(void) {
    volatile uint32_t *clk_gate = (volatile uint32_t *)0x13020000;
    volatile uint32_t *rst_ctrl = (volatile uint32_t *)0x13020004;
    *clk_gate |= (1 << 12); 
    *rst_ctrl &= ~(1 << 12);
    my_delay_us(1000);
}

void sdhci_send_cmd(uint8_t cmd, uint32_t arg) {
    volatile uint32_t *sdhci_base = (volatile uint32_t *)JH7110_SDHCI_BASE;
    sdhci_base[2] = arg;
    
    uint16_t cmd_reg = ((uint16_t)cmd << 8) | 0x1A; 
    volatile uint16_t *cmd_reg_ptr = (volatile uint16_t *)(JH7110_SDHCI_BASE + 0x0E);
    *cmd_reg_ptr = cmd_reg;

    volatile uint16_t *irq_stat = (volatile uint16_t *)(JH7110_SDHCI_BASE + 0x30);
    while (!(*irq_stat & 0x0001)) {
        for(volatile int w = 0; w < 10; w++);
    }
    *irq_stat = 0x0001;
}

/* 🚀 2階（DDR）にワープした直後に実行される、本番用メイン関数 */
void sdhci_main_stage2(void) {
    volatile unsigned int *uart = (volatile unsigned int *)0x10000000;

    *uart = '2'; // 2階に無事着地！
    *uart = 'n'; *uart = 'd'; *uart = '\n';

    *uart = '['; *uart = 'S'; *uart = 'D'; *uart = 't'; *uart = 'e'; *uart = 's'; *uart = 't';
    *uart = ']'; *uart = '\n';

    *uart = '1';
    sdhci_init_hw();
    my_delay_us(1000);

    *uart = '2';
    volatile uint8_t *sdhci_src = (volatile uint8_t *)(JH7110_SDHCI_BASE + 0x2F);
    *sdhci_src = 0x01; 
    while (*sdhci_src & 0x01) {
        my_delay_us(1);
    }

    *uart = '3';
    sdhci_send_cmd(0, 0); 
    
    *uart = '4';
    sdhci_send_cmd(8, 0x1AA);

    *uart = '5'; *uart = 'O'; *uart = 'K'; *uart = '\n';

    /* 大ボス完全撃破・ブート完了 */
    while (1) { __asm__ __volatile__("wfi"); }
}