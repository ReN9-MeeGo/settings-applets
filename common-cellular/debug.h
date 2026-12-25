#ifndef DEBUG_H
#define DEBUG_H

#include <MDebug>

#define TRACE mDebug(Q_FUNC_INFO)
#define WARNING mWarning(Q_FUNC_INFO)

#endif
