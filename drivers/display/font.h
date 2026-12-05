#ifndef FONT_H
#define FONT_H

#include <stdint.h>
#include "../framebuffer/framebuffer.h"
#include "./font_data.h"

int font_draw_char(struct framebuffer *fb,
                    uint8_t character,
                    uint64_t x, uint64_t y,
                    uint32_t foreground,
                    uint32_t background);

#endif
