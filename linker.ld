OUTPUT_FORMAT(elf64-x86-64)
OUTPUT_ARCH(i386:x86-64)
ENTRY(kmain)

/* Separate program headers make the intended MMU permissions explicit. */
PHDRS
{
    limine_requests PT_LOAD FLAGS(0x06); /* Read + write: Limine patches responses. */
    text            PT_LOAD FLAGS(0x05); /* Read + execute. */
    rodata          PT_LOAD FLAGS(0x04); /* Read only. */
    data            PT_LOAD FLAGS(0x06); /* Read + write. */
}

SECTIONS
{
    /* Higher-half region commonly used by x86-64 Limine kernels. */
    . = 0xffffffff80000000;

    /* Keep boot protocol requests in a writable load segment. */
    .limine_requests : ALIGN(8)
    {
        KEEP(*(.limine_requests_start))
        KEEP(*(.limine_requests))
        KEEP(*(.limine_requests_end))
    } :limine_requests

    . = ALIGN(CONSTANT(MAXPAGESIZE));
    .text :
    {
        *(.text .text.*)
    } :text

    . = ALIGN(CONSTANT(MAXPAGESIZE));
    .rodata :
    {
        *(.rodata .rodata.*)
    } :rodata

    . = ALIGN(CONSTANT(MAXPAGESIZE));
    .data :
    {
        *(.data .data.*)
    } :data

    /* Keep .bss last in the writable segment. */
    .bss :
    {
        *(.bss .bss.*)
        *(COMMON)
    } :data

    /DISCARD/ :
    {
        *(.eh_frame*)
        *(.note .note.*)
        *(.got .got.*)
        *(.comment)
    }
}
