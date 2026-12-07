#ifndef __PRINT_H__
#define __PRINT_H__

#include <utils/utils.h>
#include <stdarg.h>
#include <stdlib/io.h>
#include <stdint.h>

__inline void putchar(const uint8_t c) {
    uint8_t ch[6] = { c, '\r', '\n', '\b', ' ', '\b' };

    switch (c) {
        case '\r':
        case '\n':
            out(ch + 1, 2);
            break;

        case 0x7f:
            out(ch + 3, 3);
            break;

        default:
            out(ch, 1);
            break;
    }
}

__inline void puts(const char *s) {
    while(s && *s)
        putchar(*s++);
}

__inline void putnum(uint32_t n, const uint8_t sign) {
    uint8_t rev[10];
    uint8_t i = 0;

    if (sign && ((n & 0x80000000) != 0)) {
        putchar('-');
        n = (~n + 1);
    }

    if (n < 10) {
        putchar(n + '0');
        return;
    }

    while (n) {
        rev[i++] = n % 10 + '0';
        n /= 10;
    }

    do {
        putchar(rev[--i]);
    } while(i > 0);
}

__inline void printf(const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);

    int i;
    unsigned int u;
    char *s;

    while (fmt && *fmt) {
        if (*fmt != '%') {
            putchar(*fmt++);
            continue;
        }

        fmt++;
        switch (*fmt) {
            case 'c':
                i = va_arg(args, int);
                putchar(i);
                break;

            case 'd':
                i = va_arg(args, int);
                putnum(i, 1);
                break;

            case 'u':
                u = va_arg(args, unsigned int);
                putnum(u, 0);
                break;

            case 's':
                s = va_arg(args, char*);
                puts(s);
                break;

            default:
                putchar('?');
                break;
        }
        fmt++;
    }

    va_end(args);
}

#endif
