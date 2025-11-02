/* Linker script for ProOS kernel */

ENTRY(_start)

SECTIONS
{
    /* Kernel starts at 1MB (0x10000) as loaded by stage2 */
    . = 0x10000;

    .text : ALIGN(4K)
    {
        *(.text)
    }

    .rodata : ALIGN(4K)
    {
        *(.rodata)
    }

    .data : ALIGN(4K)
    {
        *(.data)
    }

    .bss : ALIGN(4K)
    {
        *(COMMON)
        *(.bss)
    }
}
