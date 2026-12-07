#ifndef LIB_INTERFACE_H
#define LIB_INTERFACE_H

#include <stdint.h>
#include <stddef.h>

int uint64_string(uint64_t value, char buffer[]);
int uint64_hex_string(uint64_t value, char buffer[]);

/* memory.c */
void *kmemmove(void *destination, const void *source, size_t size);

#endif
