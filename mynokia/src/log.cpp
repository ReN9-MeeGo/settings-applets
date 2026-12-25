#include "log.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

void logMessage(int type, const char *function, const char *format, ...)
{
    va_list args;
    va_start(args, format);

    switch (type) {
    case LogWarning:
        fprintf(stdout, "%s%s%s: ", "\033[1;31m", function, LOG_NORMAL);
        vfprintf(stdout, format, args);
        break;
    case LogCritical:
        fprintf(stdout, "%s%s%s: ", "\033[1;33m", function, LOG_NORMAL);
        vfprintf(stdout, format, args);
        break;
    case LogDebug:
    default:
        fprintf(stdout, "%s%s%s: ", "\033[1;32m\033[1m", function, LOG_NORMAL);
        vfprintf(stdout, format, args);
        break;
    case LogFatal:
        fprintf(stdout, "%s%s%s: ", "\033[1;32m", function, LOG_NORMAL);
        vfprintf(stdout, format, args);
        fprintf(stdout, "\n%s%s%s: Aborting program.", "\033[1;33m\033[1m", function, LOG_NORMAL);
        putc('\n', stdout);
        fflush(stdout);
        abort();
    }

    fprintf(stdout, "\n");
    va_end(args);
    fflush(stdout);
}
