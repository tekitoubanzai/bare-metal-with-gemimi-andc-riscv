/* =============================================================================
 * VaultOS Kernel - Minimal Main Logic (os_main.c)
 * ============================================================================= */

void os_main(void) {
    /* JH7110内蔵のUART0（シリアルポート）の物理ベースアドレス */
    volatile unsigned int *uart0 = (volatile unsigned int *)0x10000000;
    
    /* 簡易的なビジーウェイト用のデレイ関数（文字化け防止の保険） */
    for (volatile int i = 0; i < 50000; i++) { __asm__ __volatile__("nop"); }

    /* ➔ 画面に大勝利の「OS」を出力！ */
    *uart0 = ' ';
    *uart0 = 'O';
    *uart0 = 'S';
    *uart0 = '\n'; /* 改行 */

    /* 文字を完全に吐き出すのを少し待つ */
    for (volatile int i = 0; i < 50000; i++) { __asm__ __volatile__("nop"); }

    /* ➔ 任務完了！CPUを省電力モード(Wait For Interrupt)にして永眠させます */
    while (1) {
        __asm__ __volatile__("wfi");
    }
}