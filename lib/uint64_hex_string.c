#include "lib_interface.h"

int uint64_hex_string(uint64_t value, char buffer[]) {
    if (buffer == 0) {
        return -1;
    }

    char reversed[16];
    int length = 0;

    /* handle zero separately because the extraction loop needs a nonzero value */
    if (value == 0) {
        buffer[0] = '0';
        buffer[1] = '\0';
        return 1;
    }

    /* extract hexadecimal digits in reverse order */
    while (value > 0) {
        uint64_t digit = value % 16;

        /* convert the digit into its corresponding hexadecimal character */
        reversed[length] = (char)(digit < 10 ? '0' + digit : 'A' + digit - 10);
        length++;

        value /= 16;
    }

    /* reverse the extracted digits into the output buffer */
    for (int i = 0; i < length; i++) {
        buffer[i] = reversed[length - 1 - i];
    }

    buffer[length] = '\0';

    return length;
}
