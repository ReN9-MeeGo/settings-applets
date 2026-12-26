#ifndef CONNECTIVITYUIUTILS_H
#define CONNECTIVITYUIUTILS_H

// PR1.3 has two functions more than the header of the SDK.

#include "connduicommon_export.h"

class QObject;

namespace ConnUi {

class CONNDUICOMMON_EXPORT ConnectivityUIUtils
{
public:
    static void unblankDisplay();
    static void unblankDisplay(QObject *receiver, const char *returnMethod, const char *errorMethod, int timeout = -1);
    static void unlockScreen();

private:
    ConnectivityUIUtils();
    virtual ~ConnectivityUIUtils();
};

}

#endif
