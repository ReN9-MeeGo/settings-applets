#ifndef LINEREAD_H
#define LINEREAD_H

//! Buffered reader that returns one line at a time.
struct LineRead     // sizeof 0x7d18
{
    int fd;             // 0x0
    char *cur;          // 0x4
    char *end;          // 0x8
    char *line;         // 0xc
    char *limit;        // 0x10
    char needData;      // 0x14
    char lineStart;     // 0x15
    char saved;         // 0x16
    char buf[32001];    // 0x17
};

void lineread_init(LineRead *lr, int fd);
int lineread(LineRead *lr, char **line);
int lineread_count(LineRead *lr);

#endif
