
#include <stdint.h>
#include "limine.h"
#include "framebuffer.h"

/* tell Limine where the bootloader request section begins */
__attribute__((used, section(".limine_requests_start")))
static volatile uint64_t limine_requests_start_marker[4] =
    LIMINE_REQUESTS_START_MARKER;

/* declare the Limine protocol revision supported by this kernel */
__attribute__((used, section(".limine_requests")))
static volatile uint64_t limine_base_revision[3] =
    LIMINE_BASE_REVISION(6);

/* ask Limine to provide information about the available framebuffer */
__attribute__((used, section(".limine_requests")))
static volatile struct limine_framebuffer_request framebuffer_request = {
    .id = LIMINE_FRAMEBUFFER_REQUEST_ID,
    .revision = 0
};

/* tell Limine where the bootloader request section ends */
__attribute__((used, section(".limine_requests_end")))
static volatile uint64_t limine_requests_end_marker[2] =
    LIMINE_REQUESTS_END_MARKER;

void kmain(void) {
    /* stop if the bootloader does not support our requested protocol revision */
    if (!LIMINE_BASE_REVISION_SUPPORTED(limine_base_revision)) {
        for (;;) {
            __asm__ volatile ("hlt");
        }
    }

    /* make sure Limine supplied a usable framebuffer response */
    struct limine_framebuffer_response *response =
        framebuffer_request.response;

    if (!response || response->framebuffer_count == 0 ||
        !response->framebuffers || !response->framebuffers[0]) {
        for (;;) {
            __asm__ volatile ("hlt");
        }
    }

    struct limine_framebuffer *limine_fb = response->framebuffers[0];

    /* only handle RGB framebuffers */
    if (limine_fb->memory_model != LIMINE_FRAMEBUFFER_RGB) {
        for (;;) {
            __asm__ volatile ("hlt");
        }
    }

    /* translate Limine's framebuffer information into our driver structure */
    struct framebuffer fb = {
        .address = limine_fb->address,
        .width = limine_fb->width,
        .height = limine_fb->height,
        .pitch = limine_fb->pitch,
        .bpp = limine_fb->bpp,
        .red_mask_size = limine_fb->red_mask_size,
        .red_mask_shift = limine_fb->red_mask_shift,
        .green_mask_size = limine_fb->green_mask_size,
        .green_mask_shift = limine_fb->green_mask_shift,
        .blue_mask_size = limine_fb->blue_mask_size,
        .blue_mask_shift = limine_fb->blue_mask_shift
    };

    /* make sure the framebuffer format is supported by our driver */
    if (framebuffer_init(&fb) != 0) {
        for (;;) {
            __asm__ volatile ("hlt");
        }
    }

    /* clear the entire screen to black */
    framebuffer_clear(&fb, 0x000000);

    /* halt the processor while leaving the framebuffer visible */
    for (;;) {
        __asm__ volatile ("hlt");
    }
}
