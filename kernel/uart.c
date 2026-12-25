#include "uart.h"
#include "common.h"

// UART0のベースアドレス（JH7110実機仕様）
#define UART0_BASE 0x10000000UL

// レジスタオフセット (16550 / 8250 互換)
#define UART_RBR_OFFSET 0x00 // Receive Buffer Register (読み出し用)
#define UART_LSR_OFFSET 0x14 // Line Status Register (状態確認用)

// JH7110 の UART (DesignWare 8250互換) のラインステータスレジスタ
#define UART_LSR  ((*((volatile uint32_t *)(UART0_BASE + UART_LSR_OFFSET))))
#define LSR_DR    0x01  // Data Ready ビット (1なら文字あり)
#define LSR_THRE  0x20  // 送信保持レジスタ空き（Transmitter Holding Register Empty）


// 確実に4バイトアライメントされたマルチコア用ロック変数
static volatile int uart_lock __attribute__((aligned(4))) = 0;

void lock_uart() {
    // 1が返ってくる（＝すでに誰かがロック中）間はループ
    while (__sync_lock_test_and_set(&uart_lock, 1));
}

void unlock_uart() {
    __sync_lock_release(&uart_lock);
}

void uart_putc(char c) {
    // 💡 フラグチェック: 送信バッファが空になる（LSRの5番目ビットが1になる）まで絶対に待つ
    while ((UART_LSR & LSR_THRE) == 0) {
        __asm__ volatile("nop");
    }
    
    // 空いたら文字を書き込む
    volatile uint32_t *uart = (volatile uint32_t *)UART0_BASE;
    *uart = c;
}

void uart_puts(const char *s) {
    while (*s) {
        if (*s == '\n') {
            uart_putc('\r'); // 💡 改行の直前にカーソルを左端に戻すコードを自動挿入
        }
        uart_putc(*s++);
    }
}

// 💡 スピンロック付きのセキュアな文字列出力
void uart_puts_safe(const char *s) {
    lock_uart();
    uart_puts(s);
    unlock_uart();
}

/**
 * @brief 64bitの数値を16進数文字列としてUARTに出力する
 * @param val 出力したい数値 (unsigned long)
 */
void uart_put_hex(uint64_t val) {
    char hex_chars[] = "0123456789abcdef";
    uart_puts("0x");
    for (int i = 60; i >= 0; i -= 4) {
        uart_putc(hex_chars[(val >> i) & 0xf]);
    }
}

void uart_init() {
    volatile unsigned char *lcr = (volatile unsigned char *)(0x10000003);
    *lcr = 0x03; // 8n1
}

/**
 * @brief UART0に受信データが存在するか確認する関数 (ノンブロッキング)
 * @return int 1: 受信データあり, 0: データなし
 */
int uart_has_char(void) {
    return (UART_LSR & LSR_DR) ? 1 : 0; // 💡 未定義エラーを修正（LSR_DR を使用）
}

/**
 * @brief 🛡️ セキュア物理1文字受信関数（ノンブロッキング・サニタイズ仕様）
 */
char uart_getc_safe(void) {
    if (!uart_has_char()) {
        return 0; // 文字が届いていなければ即座に0を返す
    }

    // 届いている場合のみ、物理RBR（レシーバーバッファレジスタ = ベースアドレス）から1文字を回収
    volatile uint32_t *uart_rbr = (volatile uint32_t *)UART0_BASE;
    unsigned char raw_char = (unsigned char)(*uart_rbr & 0xFF);

    // 改行コードは一律 '\n' に統一
    if (raw_char == '\n' || raw_char == '\r') {
        return '\n';
    }

    // バックスペース
    if (raw_char == '\b' || raw_char == 0x7F) {
        return '\b';
    }

    // 可視文字（スペース〜~）以外はノイズとして抹殺
    if (raw_char < ' ' || raw_char > '~') {
        return 0;
    }

    return (char)raw_char;
}

/**
 * @brief UART0から1文字受信する関数 (ブロッキング：入力されるまで待機)
 * @return char 受信した文字 (ASCII)
 */
char uart_getchar(void) {
    // データが受信バッファに届くまでループして待つ
    while (!uart_has_char()) {
        __asm__ volatile("nop");
    }
    
    volatile uint32_t *rbr = (volatile uint32_t *)UART0_BASE;
    return (char)(*rbr & 0xFF);
}

/**
 * @brief 🛡️ セキュア文字列比較関数（ハミ出し防止カウント付き）
 */
int safe_strcmp(const char *s1, const char *s2, int max_len) {
    for (int i = 0; i < max_len; i++) {
        if (s1[i] != s2[i]) {
            return (unsigned char)s1[i] - (unsigned char)s2[i];
        }
        if (s1[i] == '\0') {
            return 0;
        }
    }
    return 0;
}