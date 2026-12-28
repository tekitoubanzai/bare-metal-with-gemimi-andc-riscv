.section .text.boot
.global _start

_start:
    # 1. すべての物理メモリ（PMP）のアクセス権を全面解放
    li t0, -1
    csrw pmpaddr0, t0
    li t0, 0x1f
    csrw pmpcfg0, t0

    # 2. 起動直後の予期せぬ割り込みを完全に遮断
    csrw mie, zero        
    csrw mstatus, zero    

    # 3. 自分の物理コア番号 (HartID) を直接取得
    csrr t0, mhartid
    
    # 💡 運命の分岐：Hart 1 (メインコア) 以外は、即座に永眠用ループへ飛ばす
    li t1, 1
    bne t0, t1, park_unexpected_cores

    # ─── 🛑 ここを通過できるのは Hart 1 だけ ───

    # 4. Hart 1 専用のスタックポインタを設定
    la sp, core1_stack_top

    # 5. C言語の仕様通り、BSS領域（ゼロ初期化領域）をクリア
clear_bss:
    la t0, bss_start
    la t1, bss_end
bss_loop:
    bgeu t0, t1, bss_done
    sd zero, 0(t0)
    addi t0, t0, 8
    j bss_loop

bss_done:
    # 5b. Hart 1 専用スタック領域（.stack_space）をゼロクリア

clear_stack:
    la t0, _stack_area_start
    la t1, _stack_area_end

stack_loop:
    bgeu t0, t1, stack_done
    sd zero, 0(t0)
    addi t0, t0, 8
    j stack_loop

stack_done:
    # 6. Hart 1 専用のスタックポインタを設定
    la sp, core1_stack_top

    # 7. 引数として hartid(1) と dtb_ptr をレジスタにセットして main へジャンプ
    csrr a0, mhartid
    # a1 には前段から引き継いだ dtb_ptr が入っているためそのまま保持
    tail main

    # 6. 引数として hartid(1) と dtb_ptr をレジスタにセットして main へジャンプ
    csrr a0, mhartid
    # a1 には前段から引き継いだ dtb_ptr が入っているためそのまま保持
    tail main

# ─── 💤 Hart 0, 2, 3, 4 が閉じ込められる檻 ───
park_unexpected_cores:
    wfi
    nop
    j park_unexpected_cores