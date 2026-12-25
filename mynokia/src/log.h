#ifndef LOG_H
#define LOG_H

enum LogType { LogDebug, LogWarning, LogCritical, LogFatal };

//! Print a coloured line to stdout; LogFatal aborts the program.
void logMessage(int type, const char *function, const char *format, ...);

#define LOG_BOLD    "\033[1m"
#define LOG_NORMAL  "\033[0;39m"
#define LOG_BOOL(x) ((x) ? LOG_BOLD "true" LOG_NORMAL : LOG_BOLD "false" LOG_NORMAL)
#define LOG_STR(x)  ((LOG_BOLD + (x) + LOG_NORMAL).toLatin1().constData())

#define DEBUG(...) logMessage(LogDebug, __PRETTY_FUNCTION__, __VA_ARGS__)

#endif
