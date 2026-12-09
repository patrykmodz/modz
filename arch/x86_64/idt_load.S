.global idt_load

idt_load:
    /* load the IDT into the CPU */
    lidt (%rdi)
    ret
