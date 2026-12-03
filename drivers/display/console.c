#include "console.h"
#include "font.h"
#include "../framebuffer/framebuffer.h"

#include <stdint.h>

/* framebuffer used by the console */
static struct framebuffer *console_fb = 0;

/* current cursor position, measured in character cells */
static uint64_t cursor_x = 0;
static uint64_t cursor_y = 0;

int console_init(struct framebuffer *fb) {
    /* reject an invalid framebuffer */
    if (fb == 0 || fb->address == 0) {
        return -1;
    }

    console_fb = fb;

    /* start at the top-left character cell */
    cursor_x = 0;
    cursor_y = 0;

    return 0;
}
