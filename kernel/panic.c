#include "panic.h"

#include "../drivers/display/console.h"
#include "../lib/lib_interface.h"

/* translate CPU exception vectors into readable names */
static const char *exception_names[32] = {
    "Division Error",
    "Debug",
    "Non-Maskable Interrupt",
    "Breakpoint",
    "Overflow",
    "Bound Range Exceeded",
    "Invalid Opcode",
    "Device Not Available",
    "Double Fault",
    "Coprocessor Segment Overrun",
    "Invalid TSS",
    "Segment Not Present",
    "Stack-Segment Fault",
    "General Protection Fault",
    "Page Fault",
    "Reserved",
    "x87 Floating-Point Exception",
    "Alignment Check",
    "Machine Check",
    "SIMD Floating-Point Exception",
    "Virtualisation Exception",
    "Control Protection Exception",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Hypervisor Injection Exception",
    "VMM Communication Exception",
    "Security Exception",
    "Reserved"
};

/* stop the system and report the exception */
void kpanic(uint64_t vector, uint64_t error_code, uint64_t rip) {
    char vector_string[21];
    char error_string[21];
    char rip_string[17];

    __asm__ volatile ("cli");

    if(console_is_ready() != 0) {
        uint64_hex_string(rip, rip_string);

        console_write("\n\n* KERNEL PANIC *\n\n");

        if (vector < 32) {
            console_write("exception: ");
            console_write((char *)exception_names[vector]);
            console_write("\n");
        } else {
            console_write("exception: Unknown\n");
        }

        uint64_string(vector, vector_string);
        uint64_string(error_code, error_string);

        console_write("vector: ");
        console_write(vector_string);
        console_write("\nerror code: ");
        console_write(error_string);
        console_write("\nrip: 0x");
        console_write(rip_string);
        console_write("\n\nsystem halted.\n");
    }

    for (;;) {
        __asm__ volatile ("hlt");
    }
}
