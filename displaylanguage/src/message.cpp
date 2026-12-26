#include "message.h"
#include <stdarg.h>
#include <stdio.h>

void message_print_debug(const char *function, const char *format, ...)
{
    va_list args;
    va_start(args, format);
    printf("\033[1;32m%s()\033[0;39m: ", function);
    vfprintf(stdout, format, args);
    putc('\n', stdout);
    fflush(stdout);
    va_end(args);
}

void message_print_warning(const char *function, const char *format, ...)
{
    va_list args;
    va_start(args, format);
    printf("\033[1;33m%s()\033[0;39m: ", function);
    vfprintf(stdout, format, args);
    putc('\n', stdout);
    fflush(stdout);
    va_end(args);
}

void _nothing()
{
}
