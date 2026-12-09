#ifndef LIB_INTERFACE_H
#define LIB_INTERFACE_H

#include <stdint.h>
#include <stddef.h>

int uint64_string(uint64_t value, char buffer[]);
int uint64_hex_string(uint64_t value, char buffer[]);

/* x86 io */
uint8_t inb(uint16_t port);
void outb(uint16_t port, uint8_t value);

/* memory.c */
void *kmemmove(void *destination, const void *source, size_t size);

#endif
