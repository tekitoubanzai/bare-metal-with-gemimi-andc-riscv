#ifndef CLI_H
#define CLI_H

#include "common.h"

// CLI行バッファの最大長（終端文字\0を含む）
#define CLI_MAX_LINE 128

/**
 * @brief CLIモジュールの初期化（バッファのクリアとプロンプト表示）
 */
void cli_init(void);

/**
 * @brief 1文字を受け取り、行バッファの更新やエコーバック、コマンド実行を処理する
 * @param c 入力文字 (uart_getc_safe() から取得した値)
 */
void cli_process_char(char c);



#endif /* CLI_H */