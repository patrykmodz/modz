#include "font.h"

/*
 * draw one CP437 character at the requested pixel coordinates
 *
 * returns 0 on success, or -1 if the framebuffer or coordinates are invalid
 */
int font_draw_char(struct framebuffer *fb,
                    uint8_t character,
                    uint64_t x, uint64_t y,
                    uint32_t foreground,
                    uint32_t background) {

    /* reject invalid framebuffers and characters outside the drawable area */
    if (fb == 0 ||
        fb->address == 0 ||
        fb->width < FONT_WIDTH ||
        fb->height < FONT_HEIGHT ||
        x > fb->width - FONT_WIDTH ||
        y > fb->height - FONT_HEIGHT) {
        return -1;
    }

    /* draw each row of the character's bitmap */
    for (uint64_t row = 0; row < FONT_HEIGHT; row++) {
        uint8_t bitmap = font_data[character][row];

        /* draw each pixel, starting with the most significant bit */
        for (uint64_t column = 0; column < FONT_WIDTH; column++) {
            uint8_t mask = (uint8_t)(1u << (FONT_WIDTH - 1 - column));

            uint32_t color = (bitmap & mask) ? foreground : background;

            if (framebuffer_put_pixel(fb,
                                      x + column,
                                      y + row,
                                      color) != 0) {
                return -1;
            }
        }
    }

    return 0;}
