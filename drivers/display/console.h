#ifndef CONSOLE_H
#define CONSOLE_H

struct framebuffer;

int console_init(struct framebuffer *fb);
int console_write(const char string[]);
int console_is_ready(void);

#endif
