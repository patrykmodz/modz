#include "pic.h"
#include "../../lib/lib_interface.h"

#include <stdint.h>

/* master PIC ports */
#define PIC_MASTER_COMMAND 0x20
#define PIC_MASTER_DATA    0x21

/* slave PIC ports */
#define PIC_SLAVE_COMMAND 0xA0
#define PIC_SLAVE_DATA    0xA1

/* PIC initialisation commands */
#define PIC_ICW1_INIT 0x11
#define PIC_ICW4_8086 0x01

/* interrupt vector offsets */
#define PIC_MASTER_OFFSET 0x20
#define PIC_SLAVE_OFFSET  0x28

/* initialise and remap both PICs */
void pic_init(void) {
    /* disable interrupts during reconfiguration */
    __asm__ volatile ("cli");

    /* begin initialisation */
    outb(PIC_MASTER_COMMAND, PIC_ICW1_INIT);
    outb(PIC_SLAVE_COMMAND, PIC_ICW1_INIT);

    /* assign interrupt vector offsets */
    outb(PIC_MASTER_DATA, PIC_MASTER_OFFSET);
    outb(PIC_SLAVE_DATA, PIC_SLAVE_OFFSET);

    /* configure the master/slave connection */
    outb(PIC_MASTER_DATA, 0x04);
    outb(PIC_SLAVE_DATA, 0x02);

    /* select 8086 mode */
    outb(PIC_MASTER_DATA, PIC_ICW4_8086);
    outb(PIC_SLAVE_DATA, PIC_ICW4_8086);

    /* mask all IRQ lines until their handlers are ready */
    outb(PIC_MASTER_DATA, 0xFF);
    outb(PIC_SLAVE_DATA, 0xFF);
}

/* acknowledge a handled hardware interrupt */
void pic_send_eoi(uint8_t irq) {
    if(irq >= 16) {
        return;
    }

    /* acknowledge the slave first when handling a slave IRQ */
    if(irq >= 8) {
        outb(PIC_SLAVE_COMMAND, 0x20);
    }

    outb(PIC_MASTER_COMMAND, 0x20);
}

/* prevent an IRQ from reaching the CPU */
void pic_mask_irq(uint8_t irq) {
    if(irq >= 16) {
        return;
    }

    uint16_t port;
    uint8_t mask;

    if(irq < 8) {
        port = PIC_MASTER_DATA;
    }else {
        port = PIC_SLAVE_DATA;
        irq -= 8;
    }

    mask = inb(port);
    mask |= (uint8_t)(1 << irq);

    outb(port, mask);
}

/* allow an IRQ to reach the CPU */
void pic_unmask_irq(uint8_t irq) {
    if(irq >= 16) {
        return;
    }

    uint16_t port;
    uint8_t mask;

    if(irq < 8) {
        port = PIC_MASTER_DATA;
    }else {
        port = PIC_SLAVE_DATA;
        irq -= 8;
    }

    mask = inb(port);
    mask &= (uint8_t)~(1 << irq);

    outb(port, mask);
}
