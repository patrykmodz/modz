#include <stddef.h>
#include <stdint.h>

void kmain(void)
{
    for (;;) {
        __asm__ volatile ("hlt");
    }
}
