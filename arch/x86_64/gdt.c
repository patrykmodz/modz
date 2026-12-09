#include "gdt.h"

/* define the global descriptor table */
static gdt_entry_t gdt[3];

/* define the GDT pointer */
static gdt_pointer_t gdt_pointer;

static void gdt_set_entry(
    int index,
    uint32_t limit,
    uint8_t access,
    uint8_t granularity
) {
    gdt[index].limit_low = limit & 0xFFFF;
    gdt[index].base_low = 0;
    gdt[index].base_middle = 0;
    gdt[index].access = access;
    gdt[index].granularity = (limit >> 16) & 0x0F;
    gdt[index].granularity |= granularity & 0xF0;
    gdt[index].base_high = 0;
}

void gdt_init(void) {
    /* initialise kernel code and data segments */
    gdt_set_entry(1, 0xFFFFF, 0x9A, 0xA0);
    gdt_set_entry(2, 0xFFFFF, 0x92, 0xC0);

    /* configure the GDT pointer */
    gdt_pointer.limit = sizeof(gdt) - 1;
    gdt_pointer.base = (uint64_t)&gdt;

    gdt_load(&gdt_pointer);
}
