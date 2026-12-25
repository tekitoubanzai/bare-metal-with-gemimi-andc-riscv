OUTPUT_ARCH("riscv")
ENTRY(_start)

SECTIONS
{
    /* 1. U-Boot SPL等からジャンプしてくる起点アドレス */
    . = 0x40200000;
    _text_start = .;
    
    .text : {
        KEEP(*(.text.boot))
        *(.text .text.*)
        . = ALIGN(8);
        _text_end = .;
    }

    .rodata : {
        . = ALIGN(8);
        *(.rodata .rodata.*)
    }
    
    .data : {
        . = ALIGN(8);
        *(.data .data.*)
    }

    /* BSS領域（初期値なし変数領域） */
    . = ALIGN(8);
    bss_start = .;
    .bss : {
        *(.bss .bss.*)
        *(COMMON)
    }
    . = ALIGN(8);
    bss_end = .;

    /* ─── 🔥 Hart 1 専用のスタック領域 ─── */
    .stack_space (NOLOAD) : {
        . = ALIGN(4096);
        _stack_area_start = .;
        
        /* Hart 1 用に十分な 16KB を確保 */
        . = . + 0x4000; 
        core1_stack_top = .; 
        
        _stack_area_end = .;
        end = .;
    }
}