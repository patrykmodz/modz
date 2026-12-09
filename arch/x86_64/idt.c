#include "idt.h"
#include "../kernel/panic.h"
#include "../../drivers/interrupt/pic.h"

/* exception handler entry points defined in interrupts.S */
extern void isr0(void);
extern void isr1(void);
extern void isr2(void);
extern void isr3(void);
extern void isr4(void);
extern void isr5(void);
extern void isr6(void);
extern void isr7(void);
extern void isr8(void);
extern void isr9(void);
extern void isr10(void);
extern void isr11(void);
extern void isr12(void);
extern void isr13(void);
extern void isr14(void);
extern void isr15(void);
extern void isr16(void);
extern void isr17(void);
extern void isr18(void);
extern void isr19(void);
extern void isr20(void);
extern void isr21(void);
extern void isr22(void);
extern void isr23(void);
extern void isr24(void);
extern void isr25(void);
extern void isr26(void);
extern void isr27(void);
extern void isr28(void);
extern void isr29(void);
extern void isr30(void);
extern void isr31(void);
extern void isr32(void);
extern void isr33(void);
extern void isr34(void);
extern void isr35(void);
extern void isr36(void);
extern void isr37(void);
extern void isr38(void);
extern void isr39(void);
extern void isr40(void);
extern void isr41(void);
extern void isr42(void);
extern void isr43(void);
extern void isr44(void);
extern void isr45(void);
extern void isr46(void);
extern void isr47(void);

/* reserve space for all 256 interrupt vectors */
static idt_entry_t idt[256];

/* pointer loaded into the CPU's IDTR */
static idt_pointer_t idt_pointer;

/* interrupt handler addresses */
static void (*isr_handlers[48])(void) = {
    /* exceptions */
    isr0, isr1, isr2, isr3,
    isr4, isr5, isr6, isr7,
    isr8, isr9, isr10, isr11,
    isr12, isr13, isr14, isr15,
    isr16, isr17, isr18, isr19,
    isr20, isr21, isr22, isr23,
    isr24, isr25, isr26, isr27,
    isr28, isr29, isr30, isr31,

    /* hardware IRQs */
    isr32, isr33, isr34, isr35,
    isr36, isr37, isr38, isr39,
    isr40, isr41, isr42, isr43,
    isr44, isr45, isr46, isr47
};

static void idt_set_entry(
    uint8_t vector,
    uint64_t handler,
    uint16_t selector,
    uint8_t attributes
) {
    idt[vector].offset_low = handler & 0xFFFF;
    idt[vector].selector = selector;
    idt[vector].ist = 0;
    idt[vector].attributes = attributes;
    idt[vector].offset_middle = (handler >> 16) & 0xFFFF;
    idt[vector].offset_high = (handler >> 32) & 0xFFFFFFFF;
    idt[vector].reserved = 0;
}

/* acknowledge a hardware interrupt */
static void irq_handler(uint64_t vector) {
    uint8_t irq = (uint8_t)(vector - 32);

    pic_send_eoi(irq);
}

/* dispatch CPU exceptions and hardware interrupts */
void interrupt_handler(uint64_t vector, uint64_t error_code, uint64_t rip) {
    if (vector >= 32 && vector <= 47) {
        irq_handler(vector);
        return;
    }

    kpanic(vector, error_code, rip);
}

void idt_init(void) {
    /* register the first 32 CPU exception handlers */
    for (uint8_t i = 0; i < 48; i++) {
        idt_set_entry(
            i,
            (uint64_t)isr_handlers[i],
            0x08,
            0x8E
        );
    }

    /* configure the IDT pointer */
    idt_pointer.limit = sizeof(idt) - 1;
    idt_pointer.base = (uint64_t)&idt;

    /* keep hardware interrupts disabled until handlers are ready */
    __asm__ volatile ("cli");

    idt_load(&idt_pointer);
}
