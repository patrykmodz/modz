#ifndef FRAMEBUFFER_H
#define FRAMEBUFFER_H

#include <stdint.h>

struct framebuffer {
    void *address; /* memory address where the framebuffer starts */
    uint64_t width; /* screen dimension */
    uint64_t height; /* screen dimension */
    /* number of bytes between the beginning of one row and the beginning of the next */
    uint64_t pitch;
    uint16_t bpp; /* bits per pixel */

    /* describes how colour information is stored inside a pixel
    mask size tells us how many bits a colour channel occupies */
    uint8_t red_mask_size;
    uint8_t red_mask_shift;
    uint8_t green_mask_size;
    uint8_t green_mask_shift;
    uint8_t blue_mask_size;
    uint8_t blue_mask_shift;
};

int framebuffer_init(struct framebuffer *fb);
int framebuffer_put_pixel(struct framebuffer *fb, uint64_t x, uint64_t y, uint32_t color);
void framebuffer_clear(struct framebuffer *fb, uint32_t color);
int framebuffer_fill_rect(struct framebuffer *fb, uint64_t x, uint64_t y, uint64_t width, uint64_t height, uint32_t color);

#endif
