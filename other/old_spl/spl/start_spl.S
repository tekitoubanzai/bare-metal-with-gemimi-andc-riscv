
.section .text
.globl _start
_start:
    # 1. とにかく 'Z' を出す (これが成功しているため)
    li t0, 0x10000000
    li t1, 'Z'
    sb t1, 0(t0)

    /* 1. HARTID の取得 */
    csrr tp, mhartid
    
    # ベースアドレス 0x10000000 に t0 を書き出す (バイナリ値が出る)
    li t1, 0x10000000
    sb t0, 0(t1)

    /* 2. Core0 かどうか判定 */
    # tp に mhartid が入っている
    bnez tp, 2f        # tp(mhartid) が 0 でなければ(Core1以上なら) 2f へ飛ぶ

    # 2. スタックポインタを 0x08002000 に仮置き
    li sp, 0x08002000

    /* --- ウォッチドッグタイマーの停止 --- */
    # JH7110 WDT base: 0x13070000
    # 一般的な停止方法: WDT_CR の Enable ビットを 0 にする
    li t0, 0x13070000
    li t1, 0x0        # 0 を書き込んで無効化
    sw t1, 0(t0)      # WDT_CR (offset 0)
    
    # 停止だけでなく、タイマーをリセット(Kick)し続ける
    li t0, 0x13070000
    li t1, 0x76    # 一般的にWDT_CRRへの書き込みは0x76
    sw t1, 0xC(t0) # WDT_CRR (offset 0xC) に書き込み

    # 必要に応じて、タイムアウト時間を最大にしてリセットを遠ざける
    # WDT_TORR (offset 0x04) に 0xF (最大値) を書き込む
    li t1, 0xF
    sw t1, 4(t0)

    call board_init_f

    li t1, 'B'  # 初期化後
    sb t1, 0(t0)

    la t0, trap_handler
    csrw mtvec, t0  # mtvec に例外用ジャンプ先を登録
    j hang

2:
    # Core1 以上の HART はここで無限ループ
    wfi                # Wait For Interrupt (低電力待機)
    j 2b               # 割り込みが入ってもまたここに戻る

hang:
    wfi
    j hang

# mtvec にセットする例外ハンドラ
trap_handler:
    li t0, 0x10000000
    li t1, 'E'  # 例外(Exception)が発生したら 'E' を出力して止まる
    sb t1, 0(t0)
    j .