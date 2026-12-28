#include "cli.h"
#include "uart.h"


// #include "mmu.h"

// 行バッファと入力位置インデックス
static char line_buf[CLI_MAX_LINE];
static int line_pos = 0;

/**
 * @brief 入力された文字列（コマンド）を解析して実行する内部関数
 * @param cmd ヌル終端された入力コマンド文字列
 */
static void execute_command(const char *cmd) {
    // 1. 空入力（エンターのみ押下）の場合は何もしない
    if (cmd[0] == '\0') {
        return;
    }

    // 2. help コマンド
    if (safe_strcmp(cmd, "help", 4) == 0 && (cmd[4] == '\0' || cmd[4] == ' ')) {
        uart_puts("Available Shell Commands:\n");
        uart_puts("  help      - Show this help menu\n");
        uart_puts("  meminfo   - Display kernel memory pool status\n");
        uart_puts("  clear     - Clear terminal screen\n");
        uart_puts("  reboot    - Lockup system safely (WFI Loop)\n");
    }
    // 3. meminfo コマンド（アロケーター状態表示）
    else if (safe_strcmp(cmd, "meminfo", 7) == 0 && (cmd[7] == '\0' || cmd[7] == ' ')) {
        uart_puts("--- Kernel Memory Allocator Status ---\n");
        uart_puts("Pool Base Addr : 0x40400000\n");
        uart_puts("Managed Pages  : 512 Pages (2MB)\n");
        uart_puts("Page Size      : 4096 Bytes\n");
        uart_puts("Status         : Dynamic Signature Lock Active\n");
    }
    // 4. clear コマンド (ANSIエスケープシーケンスによる画面消去)
    else if (safe_strcmp(cmd, "clear", 5) == 0 && (cmd[5] == '\0' || cmd[5] == ' ')) {
        uart_puts("\033[2J\033[H");
    }
    // 5. reboot / halt コマンド
    else if (safe_strcmp(cmd, "reboot", 6) == 0 && (cmd[6] == '\0' || cmd[6] == ' ')) {
        uart_puts("🔒 System shutting down into secure WFI state...\n");
        while (1) {
            __asm__ volatile("wfi");
        }
    }

    // 💡 【追加】仮想メモリ（MPRV）動作確認テストコマンド
    // else if (safe_strcmp(cmd, "mtest", 5) == 0 && (cmd[5] == '\0' || cmd[5] == ' ')) {
    //     uintptr_t test_va = mmu_get_mtest_va();
    //     uint64_t test_val = 0xABCDEF1234567890UL;

    //     if (test_va == 0) {
    //         uart_puts("🚨 FAIL: mtest VA is not mapped.\n");
    //     } else {
    //         uart_puts("🧪 Testing Sv39 Virtual Memory via MPRV at ");
    //         uart_put_hex(test_va);
    //         uart_puts("...\n");

    //         mmu_write64_via_mprv(test_va, test_val);
    //         uart_puts("  -> Wrote via Sv39 MMU: ");
    //         uart_put_hex(test_val);
    //         uart_puts("\n");

    //         uint64_t read_back = mmu_read64_via_mprv(test_va);
    //         uart_puts("  -> Read back via Sv39 MMU: ");
    //         uart_put_hex(read_back);
    //         uart_puts("\n");

    //         if (read_back == test_val) {
    //             uart_puts("✅ SUCCESS: Sv39 Virtual Memory Access Verified!\n");
    //         } else {
    //             uart_puts("🚨 FAIL: Mismatch in Virtual Memory Access!\n");
    //         }
    //     }
    // }

    // 6. 不明なコマンド
    else {
        uart_puts("🚨 Unknown Command: ");
        uart_puts(cmd);
        uart_puts("\nType 'help' for command list.\n");
    }
}

void cli_init(void) {
    line_pos = 0;
    for (int i = 0; i < CLI_MAX_LINE; i++) {
        line_buf[i] = 0;
    }
    uart_puts("🛡️ Secure Shell Ready.\n> ");
}

void cli_process_char(char c) {
    // 0（入力なし）の場合は即復帰
    if (c == 0) {
        return;
    }

    // 1. エンターキー（'\n'）押下時
    if (c == '\n') {
        uart_putc('\r');
        uart_putc('\n');
        
        // バッファ終端を明示的にヌル文字にする
        line_buf[line_pos] = '\0';

        // コマンド解析と実行
        execute_command(line_buf);

        // 次の入力に備えてバッファ初期化とプロンプト再描画
        line_pos = 0;
        line_buf[0] = '\0';
        uart_puts("> ");
    }
    // 2. バックスペース（'\b'）処理
    else if (c == '\b') {
        if (line_pos > 0) {
            line_pos--;
            line_buf[line_pos] = '\0';
            uart_puts("\b \b"); // 端末上で一文字消去
        }
    }
    // 3. 通常の文字入力
    else {
        // バッファ溢れ（バッファオーバフロー）を厳格に防御
        if (line_pos < CLI_MAX_LINE - 1) {
            line_buf[line_pos++] = c;
            uart_putc(c); // 入力された文字のエコーバック
        } else {
            // バッファ上限到達時はベル音または警告としてエコーバックをスキップ
            // （または視覚的に無視）
        }
    }
}