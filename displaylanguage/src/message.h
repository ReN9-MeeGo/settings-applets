#ifndef MESSAGE_H
#define MESSAGE_H

//! Used by the macros in a release build, does nothing.
void _nothing();

//! Print a line in colour with the name of the caller.
void message_print_warning(const char *function, const char *format, ...);
void message_print_debug(const char *function, const char *format, ...);

#define DCP_FUNC_START _nothing();
#define DCP_FUNC_END _nothing();

#endif
