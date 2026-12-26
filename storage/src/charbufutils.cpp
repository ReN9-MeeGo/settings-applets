#include "charbufutils.h"

char *charbufutils::appendPath(const char *path, const char *name)
{
    int length = 0;
    for (const char *p = path; *p; p++) {
        length++;
    }
    for (const char *p = name; *p; p++) {
        length++;
    }

    char *result = new char[length + 2];
    char *out = result;
    while (*path) {
        *out++ = *path++;
    }
    *out++ = '/';
    while (*name) {
        *out++ = *name++;
    }
    *out = 0;
    return result;
}
