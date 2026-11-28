#include "framebuffer.h"

/* 0 - success
-1 - failure
*/

int framebuffer_init(struct framebuffer *fb) {
    /* ensure address is valid */
    if (!fb) {
        return -1;
    }
    
    if(!fb->address) {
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
