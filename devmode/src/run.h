#ifndef RUN_H
#define RUN_H

#include <stdarg.h>

//! Runs a command with the given arguments up to 0, returns a descriptor to read its output from.
int runFg(const char *command, ...);

//! Runs a command detached from the applet.
void vrunBg(const char *command, va_list ap);

#endif
