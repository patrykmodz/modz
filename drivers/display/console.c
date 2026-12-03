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

int console_write(const char string[]) {
    if(!console_fb || !string) {
        return -1;
    }
    for(int i = 0; string[i] != '\0'; i++) {
        char character = string[i];
        /* check for newline */
        if (string[i] == '\n') {
            cursor_y++;
            cursor_x = 0;
            continue;
        /* word wrapping */
        } else if(cursor_x >= console_fb->width / FONT_WIDTH) {
            cursor_y++;
            cursor_x = 0;
        }
        if(font_draw_char(console_fb, (uint8_t)character, cursor_x * FONT_WIDTH, cursor_y * FONT_HEIGHT, 0xFFFFFF, 0x000000) != 0) {
            return -1;
        }
        cursor_x++;
    }
    return 0;
}

/*
int font_draw_char(struct framebuffer *fb,
                    uint8_t character,
                    uint64_t x, uint64_t y,
                    uint32_t foreground,
                    uint32_t background);

#define FONT_WIDTH 8
#define FONT_HEIGHT 16
*/
