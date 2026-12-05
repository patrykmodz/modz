#include "lib_interface.h"
#include <stdint.h>

/*
 * move a block of memory, safely handling overlapping regions
 *
 * returns the original destination pointer
 */
void *kmemmove(void *destination, const void *source, size_t size) {
    unsigned char *dest = destination;
    const unsigned char *src = source;

    /* nothing needs to be copied if both pointers are identical */
    if (dest == src || size == 0) {
        return destination;
    }

    /* copy forwards when the destination is before the source */
    if ((uintptr_t)dest < (uintptr_t)src) {
        for (size_t i = 0; i < size; i++) {
            dest[i] = src[i];
        }
    }
    /* copy backwards when the destination is after the source */
    else {
        for (size_t i = size; i > 0; i--) {
            dest[i - 1] = src[i - 1];
        }
    }

    return destination;
}
