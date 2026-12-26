#include "run.h"
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

static void vrun(const char *command, va_list ap)
{
    const char *argv[100];
    const char *arg;
    int argc = 1;

    argv[0] = command;
    while (argc < 99 && (arg = va_arg(ap, const char *))) {
        argv[argc++] = arg;
    }
    argv[argc] = 0;
    execve(command, (char **)argv, environ);
    exit(1);
}

int runFg(const char *command, ...)
{
    int fds[2];
    pipe(fds);
    switch (fork()) {
    case -1:
        exit(1);
    case 0:
        dup2(fds[1], 1);
        close(fds[0]);
        close(fds[1]);
        va_list ap;
        va_start(ap, command);
        vrun(command, ap);
        va_end(ap);
        _exit(0);
    }
    close(fds[1]);
    return fds[0];
}

void vrunBg(const char *command, va_list ap)
{
    switch (fork()) {
    case -1:
        exit(1);
    case 0:
        setsid();
        switch (fork()) {
        case -1:
            exit(1);
        case 0:
            vrun(command, ap);
        }
        _exit(0);
    }
    wait(0);
}
