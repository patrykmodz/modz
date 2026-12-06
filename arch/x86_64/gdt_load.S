.global gdt_load

gdt_load:
    /* load the new GDT */
    lgdt (%rdi)

    /* reload data segment registers */
    mov $0x10, %ax
    mov %ax, %ds
    mov %ax, %es
    mov %ax, %ss

    /* reload the code segment register */
    pushq $0x08
    leaq .reload_cs(%rip), %rax
    pushq %rax
    lretq

.reload_cs:
    ret
