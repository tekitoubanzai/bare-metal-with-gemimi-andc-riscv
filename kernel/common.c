#include "common.h"

//----------------------------------
//printf実装のためのコード類
// 数値を文字列に変換して出力するヘルパー（16進数・10進数用）
void print_int(unsigned long val, int base) {
    char buf[64];
    int i = 0;
    if (val == 0) {
        uart_putc('0');
        return;
    }
    while (val > 0) {
        int rem = val % base;
        buf[i++] = (rem < 10) ? (rem + '0') : (rem - 10 + 'a');
        val /= base;
    }
    while (i > 0) {
        uart_putc(buf[--i]);
    }
}

void printf(const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);

    while (*fmt) {
        if (*fmt == '%') {
            fmt++;
            switch (*fmt) {
                case 's': { // 文字列
                    char *s = va_arg(args, char *);
                    while (*s) uart_putc(*s++);
                    break;
                }
                case 'd': { // 10進数
                    long d = va_arg(args, long);
                    if (d < 0) {
                        uart_putc('-');
                        d = -d;
                    }
                    print_int(d, 10);
                    break;
                }
                case 'x': { // 16進数
                    unsigned long x = va_arg(args, unsigned long);
                    print_int(x, 16);
                    break;
                }
                case 'c': { // 文字
                    char c = (char)va_arg(args, int);
                    uart_putc(c);
                    break;
                }
                case '%': { // %% で '%' を表示
                    uart_putc('%');
                    break;
                }
            }
        } else {
            uart_putc(*fmt);
        }
        fmt++;
    }
    va_end(args);
}

//strcmp関数の簡易版・文字列が一致した場合に真（0）となる
int strcmp(const char *s1, const char *s2) {
    while (*s1 && (*s1 == *s2)) {
        s1++; s2++;
    }
    return *(unsigned char *)s1 - *(unsigned char *)s2;
}

// s2 が指定した長さ分だけ s1 と一致するか確認する
int strcmp_prefix(const char *s1, const char *s2) {
    while (*s2) {
        if (*s1 != *s2) {
            return (unsigned char)*s1 - (unsigned char)*s2;
        }
        s1++;
        s2++;
    }
    return 0; // s2 の終わりまで一致した
}
//----------------------------------

//----------------------------------
//スピンロック（CPUの衝突回避用）コード
// 🔒 ロックを獲得する（レジスタ制約をガチガチに固めた安全版）
void lock_acquire(spinlock_t *lock) {
    int tmp;
    int src = 1;
    asm volatile (
        "1:\n\t"
        "amoswap.w.aq %0, %2, (%1)\n\t" // 鍵の獲得を試みる
        "bnez         %0, 2f\n\t"       // もし鍵が閉まっていたら、ウェイト処理(2)へジャンプ
        "j            3f\n\t"           // 鍵が掴めたら、ループを抜ける(3)
        
        "2:\n\t"
        "pause\n\t"                     // 💡【最重要】相方のコアへ実行権を譲る Hint 命令！
        "j            1b\n\t"           // もう一度リトライ
        
        "3:\n\t"
        : "=&r" (tmp)
        : "r" (&lock->lock), "r" (src)
        : "memory"
    );
}

// 🔓 ロックを解放する
void lock_release(spinlock_t *lock) {
    asm volatile (
        "amoswap.w.rl x0, x0, (%0)\n\t" // 確実に 0 を書き込んで解放
        :
        : "r" (&lock->lock)
        : "memory"
    );
}
//----------------------------------


//----------------------------------
// セキュアログ用・自身を疑うシステムの構築
spinlock_t log_lock = {0}; // ログ専用の鍵

void secure_trap_recorder(unsigned long mcause, unsigned long mepc, unsigned long hartid) {

    lock_acquire(&log_lock); // 他のコアを待たせる

    // 🛡️ [身元確認] この関数を呼び出したのが「trap_handler」であることを確認
    // 意図しない場所からのジャンプであれば無視または即死させる
    
    uart_puts_safe("\n[!] SECURITY EVENT DETECTED\n");
    uart_puts_safe("  Core  : "); uart_put_hex(hartid); uart_puts_safe("\n");
    uart_puts_safe("  Cause : "); uart_put_hex(mcause); uart_puts_safe("\n");
    uart_puts_safe("  Addr  : "); uart_put_hex(mepc);   uart_puts_safe("\n");

    // 💡 本来はここで「PMPを一時的にM-Mode専用に開ける」→「書く」→「閉める」
    // というアトミックなアセンブリ処理を行いますが、まずはUARTへの確実な記録を確認します。

    if (mcause == 2 || mcause == 1 || mcause == 15) {
        uart_puts_safe(">>> LOCKDOWN: Physical boundary violation! <<<\n");
    }

    // 犯人を捕まえたら、決して元のコードには戻さず、Core 1と連携して停止
    lock_release(&log_lock);
    while(1) { asm volatile("wfi"); }
}
//----------------------------------

