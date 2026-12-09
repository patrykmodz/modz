#include <stdint.h>

#include "limine.h"
#include "framebuffer.h"
#include "../drivers/display/font.h"
#include "../drivers/display/console.h"
#include "../lib/lib_interface.h"
#include "../arch/x86_64/gdt.h"
#include "../arch/x86_64/idt.h"
#include "../drivers/interrupt/pic.h"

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

/* stop the processor when the kernel cannot continue */
static void halt_cpu(void) __attribute__((noreturn));

static void halt_cpu(void) {
    for (;;) {
        __asm__ volatile ("hlt");
    }
}

/* retrieve and validate the framebuffer provided by Limine */
static int framebuffer_setup(struct framebuffer *fb) {
    struct limine_framebuffer_response *response =
        framebuffer_request.response;

    if (!response || response->framebuffer_count == 0 ||
        !response->framebuffers || !response->framebuffers[0]) {
        return -1;
    }

    struct limine_framebuffer *limine_fb = response->framebuffers[0];

    /* only handle RGB framebuffers */
    if (limine_fb->memory_model != LIMINE_FRAMEBUFFER_RGB) {
        return -1;
    }

    /* translate Limine's information into our driver structure */
    *fb = (struct framebuffer) {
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

    return framebuffer_init(fb);
}

/* displays useful debug information */
static int display_debug(struct framebuffer *fb) {
    framebuffer_clear(fb, 0x000000);

    // if (font_draw_char(fb, 'a', 100, 100, 0xFFFFFF, 0x000000) != 0 ||
    //     font_draw_char(fb, 'b', 120, 100, 0xFFFFFF, 0x000000) != 0 ||
    //     font_draw_char(fb, 'c', 140, 100, 0xFFFFFF, 0x000000) != 0) {
    //     return -1;
    // }

    console_write("modz kernel.\n\n");
    console_write("debug info:\n");
    /*
    fb->width (uint64_t)
    fb->height (uint64_t)
    console_fb->width
    console_fb->height
    */
    char sw[21];
    char sh[21];
    uint64_string(fb->width, sw);
    uint64_string(fb->height, sh);


    /* print screen resolution */
    console_write("resolution: ");
    console_write(sw);
    console_write("x");
    console_write(sh);
    console_write("\n");

    /* framebuffer */
    char hex[17];
    char number[21];

    console_write("\nframebuffer address: ");
    uint64_hex_string((uint64_t)fb->address, hex);
    console_write(hex);

    console_write("\nframebuffer height: ");
    uint64_string(fb->height, number);
    console_write(number);

    console_write("\nframebuffer pitch: ");
    uint64_string(fb->pitch, number);
    console_write(number);
    console_write("\n");

    return 0;
}

static int test_console_scrolling(struct framebuffer *fb) {
    uint64_t j = 0;
    for (uint64_t i = 0; i < 1200; i++) {
        console_write("testing console scrolling");
        char js[21];
        uint64_string(j, js);
        console_write(js);
        console_write("\n");
        j++;

        /* small delay here */
        for(volatile int i = 0; i < 10000000; i++) {}
    }
    return 0;
}

void kmain(void) {
    /* stop if the bootloader does not support our requested protocol revision */
    if (!LIMINE_BASE_REVISION_SUPPORTED(limine_base_revision)) {
        halt_cpu();
    }

    gdt_init();
    idt_init();
    pic_init();

    struct framebuffer fb;

    if (framebuffer_setup(&fb) != 0) {
        halt_cpu();
    }

    if (console_init(&fb) != 0) {
        halt_cpu();
    }

    if (display_debug(&fb) != 0) {
        halt_cpu();
    }

    // if (test_console_scrolling(&fb) != 0) {
    //     halt_cpu();
    // }

    pic_unmask_irq(1);
    __asm__ volatile ("sti");

    for (;;) {
        __asm__ volatile ("hlt");
    }
}
