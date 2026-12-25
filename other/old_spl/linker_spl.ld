OUTPUT_ARCH("riscv")
ENTRY(_start)

MEMORY
{
    /* ➔ 起動時の一切の矛盾を消すため、基準を完全にSRAM(1階)に固定します */
    sram (rwxa) : ORIGIN = 0x08020000, LENGTH = 3K
}

SECTIONS
{
    .text : {
        _text_start = .;
        *(.text._start)
        *(.text .text.*)
        _text_end = .;
    } > sram

.rodata : {
        _rodata_start = .;
        *(.rodata)
        *(.rodata.*)
        
        /* ★この一行を追記！ リンカに「.keep_csr に属するデータは死んでも残せ」と命令します */
        KEEP(*(.keep_csr))
        
        _rodata_end = .;
    } > sram

    .data : {
        _data_start = .;
        *(.data .data.*)
        _data_end = .;
    } > sram

    .bss : {
        . = ALIGN(8);
        _bss_start = .;
        *(.bss .bss.*)
        *(COMMON)
        . = ALIGN(8);
        _bss_end = .;
    } > sram

    _spl_bin_end = .;
    
    /* 修正後：1階（SRAM）の安全な場所（0x08023F00）を指定する */
    _stack_pointer = 0x08022000;

    /DISCARD/ : {
        *(.comment) *(.eh_frame) *(.eh_frame_hdr)
    }
}