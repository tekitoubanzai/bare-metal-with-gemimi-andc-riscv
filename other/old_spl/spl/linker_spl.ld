
MEMORY { .spl_mem : ORIGIN = 0x8000000, LENGTH = 0x40000 }

ENTRY(_start)

SECTIONS
{
    .text : {
        *(.text*)
    } > .spl_mem
    .rodata : { *(.rodata*) } > .spl_mem
    .data : { *(.data*) } > .spl_mem
    .bss : {
        __bss_start = .;
        *(.bss*)
        __bss_end = .;
    } > .spl_mem
}