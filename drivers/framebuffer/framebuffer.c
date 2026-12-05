#include "framebuffer.h"

/* 0 - success
-1 - failure
*/

int framebuffer_init(struct framebuffer *fb) {
    /* ensure address is valid */
    if (!fb || !fb->address) {
        return -1;
    }

    /* ensure framebuffer has non-zero dimensions */
    if(fb->width == 0 || fb->height == 0) {
        return -1;
    }

    /* ensure pixel format is 32 bits per pixel */
    if (fb->bpp != 32) {
        return -1;
    }

    /* check for integer overflow before calculating the minimum row size */
    if(fb->width > UINT64_MAX/4) {
        return -1;
    }

    /* ensure pitch can hold an entire row of 32-bit pixels */
    if (fb->pitch < fb->width * 4) {
        return -1;
    }

    /* rejects a red, green or blue mask size of zero or greater than 32 */
    if(fb->red_mask_size == 0 || fb->red_mask_size > 32
    || fb->green_mask_size == 0 || fb->green_mask_size > 32
    || fb->blue_mask_size == 0 || fb->blue_mask_size > 32) {
        return -1;
    }

    /* ensure mask size + mask shift does not exceed 32 bits */
    if(fb->red_mask_size + fb->red_mask_shift > 32
    || fb->green_mask_size + fb->green_mask_shift > 32
    || fb->blue_mask_size + fb->blue_mask_shift > 32) {
        return -1;
    }

    uint32_t red_mask = (fb->red_mask_size == 32 ? UINT32_MAX : (1U << fb->red_mask_size) - 1) << fb->red_mask_shift;
    uint32_t green_mask = (fb->green_mask_size == 32 ? UINT32_MAX : (1U << fb->green_mask_size) - 1) << fb->green_mask_shift;
    uint32_t blue_mask = (fb->blue_mask_size == 32 ? UINT32_MAX : (1U << fb->blue_mask_size) - 1) << fb->blue_mask_shift;

    /* reject overlapping channels */
    if ((red_mask & green_mask) != 0 ||
    (red_mask & blue_mask) != 0 ||
    (green_mask & blue_mask) != 0) {
        return -1;
    }

    return 0;
}

int framebuffer_put_pixel(struct framebuffer *fb,
                          uint64_t x, uint64_t y,
                          uint32_t color) {
    /* fb and fb->address must not be NULL */
    if (!fb || !fb->address) {
        return -1;
    }

    /* x is less than fb->width
    y is less than fb->height */
    if (x >= fb->width || y >= fb->height) {
        return -1;
    }

    /* calculate pixel address */
    uint64_t offset = (y * fb->pitch) + (x * 4);
    uint8_t *pixel_address = (uint8_t *)fb->address + offset;

    uint8_t red = (color >> 16) & 0xFF;
    uint8_t green = (color >> 8)  & 0xFF;
    uint8_t blue = color & 0xFF;

    /* calculate the maximum value representable by each colour channel */
    uint32_t red_max = (fb->red_mask_size == 32 ? UINT32_MAX : (1U << fb->red_mask_size) - 1);
    uint32_t green_max = (fb->green_mask_size == 32 ? UINT32_MAX : (1U << fb->green_mask_size) - 1);
    uint32_t blue_max = (fb->blue_mask_size == 32 ? UINT32_MAX : (1U << fb->blue_mask_size) - 1);

    /* scale each 8-bit channel to its framebuffer range */
    uint32_t red_scaled = ((uint64_t)red * red_max) / 255;
    uint32_t green_scaled = ((uint64_t)green * green_max) / 255;
    uint32_t blue_scaled = ((uint64_t)blue * blue_max) / 255;

    /* combine channels into a single 32-bit pixel */
    uint32_t pixel = (red_scaled << fb->red_mask_shift) | (green_scaled << fb->green_mask_shift) | (blue_scaled << fb->blue_mask_shift);

    /* write pixel value to framebuffer memory */
    *(volatile uint32_t *)pixel_address = pixel;

    return 0;
}

void framebuffer_clear(struct framebuffer *fb, uint32_t color) {
    if (!fb || !fb->address) {
        return;
    }

    for (uint64_t y = 0; y < fb->height; y++) {
        for (uint64_t x = 0; x < fb->width; x++) {
            framebuffer_put_pixel(fb, x, y, color);
        }
    }
}

int framebuffer_fill_rect(struct framebuffer *fb, uint64_t x, uint64_t y, uint64_t width, uint64_t height, uint32_t color) {
    /* reject invalid framebuffers */
    if (!fb || !fb->address) {
        return -1;
    }

    /* reject empty or oversized rectangles */
    if (width == 0 || height == 0 ||
        width > fb->width || height > fb->height) {
        return -1;
    }

    /* reject rectangles that extend beyond the framebuffer */
    if (x > fb->width - width ||
        y > fb->height - height) {
        return -1;
    }

    for (uint64_t row = 0; row < height; row++) {
        for (uint64_t column = 0; column < width; column++) {
            if (framebuffer_put_pixel(fb, x + column, y + row, color) != 0) {
                return -1;
            }
        }
    }

    return 0;
}

/*
width == 0
height == 0
x > fb->width - width
y > fb->height - height
*/
