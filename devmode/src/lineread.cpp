#include "lineread.h"
#include <string.h>
#include <unistd.h>

// Returns the length of the next line, 0 if more data is needed, -1 at the end or on an error
int lineread(LineRead *lr, char **line)
{
    if (lr->cur == lr->end) {
        if (!lr->needData) {
            lr->needData = 1;
            return 0;
        }
        if (lr->lineStart) {
            lr->line = lr->cur = lr->buf;
        }
        int n = read(lr->fd, lr->cur, lr->limit - lr->cur);
        if (n <= 0) {
            lr->end = lr->cur;
            *line = (char *)n;
            return -1;
        }
        lr->end = lr->cur + n;
    } else {
        *lr->cur = lr->saved;
        lr->line = lr->cur;
    }

    while (lr->end > lr->cur) {
        if (*lr->cur++ == '\n') {
            lr->lineStart = 1;
            lr->saved = *lr->cur;
            *lr->cur = 0;
            lr->needData = 0;
            *line = lr->line;
            return lr->cur - lr->line;
        }
    }

    lr->needData = 1;
    if (lr->cur == lr->limit) {
        if (lr->line == lr->buf) {
            lr->lineStart = 1;
            *line = lr->line;
            *lr->cur = 0;
            return -1;
        }
        memmove(lr->buf, lr->line, lr->end - lr->line);
        lr->cur = lr->end = lr->end + (lr->buf - lr->line);
        lr->line = lr->buf;
    }
    lr->lineStart = 0;
    return 0;
}

int lineread_count(LineRead *lr)
{
    return lr->end - lr->cur;
}

void lineread_init(LineRead *lr, int fd)
{
    lr->fd = fd;
    lr->cur = lr->end = 0;
    lr->limit = lr->buf + sizeof(lr->buf) - 1;
    lr->lineStart = 1;
    lr->needData = 1;
}
