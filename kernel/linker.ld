/* generate a 64-bit x86 executable */
OUTPUT_FORMAT(elf64-x86-64)

/* tell the linker to start execution at kmain */
ENTRY(kmain)

/* define the memory segments and their permissions */
PHDRS
{
    limine_requests PT_LOAD FLAGS(0x06);
    text PT_LOAD FLAGS(0x05);
    rodata PT_LOAD FLAGS(0x04);
    data PT_LOAD FLAGS(0x06);
}

SECTIONS
{
    /* place the kernel in the higher half of the address space */
    . = 0xffffffff80000000;

    /* keep the Limine requests together and in the correct order */
    .limine_requests : {
        KEEP(*(.limine_requests_start))
        KEEP(*(.limine_requests))
        KEEP(*(.limine_requests_end))
    } :limine_requests

    /* executable code */
    . = ALIGN(CONSTANT(MAXPAGESIZE));
    .text : {
        *(.text .text.*)
    } :text

    /* read-only data */
    . = ALIGN(CONSTANT(MAXPAGESIZE));
    .rodata : {
        *(.rodata .rodata.*)
    } :rodata

    /* build ID, if present */
    .note.gnu.build-id : {
        *(.note.gnu.build-id)
    } :rodata

    /* initialised writable data */
    . = ALIGN(CONSTANT(MAXPAGESIZE));
    .data : {
        *(.data .data.*)
    } :data

    /* zero-initialised data */
    .bss : {
        *(.bss .bss.*)
        *(COMMON)
    } :data

    /* discard sections that the kernel does not need */
    /DISCARD/ : {
        *(.eh_frame*)
        *(.note .note.*)
        *(.got .got.*)
    }
}
