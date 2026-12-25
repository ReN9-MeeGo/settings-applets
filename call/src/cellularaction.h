#ifndef CELLULARACTION_H
#define CELLULARACTION_H

// Draft from tools/genheaders.py with changes by hand. The enum values are unknown.

#include <QString>

class CellularAction
{
public:
    enum DivertType { DivertType_0 };

    // 0x14 bytes, copied by QList<CellularAction>; the names are guesses
    int type;           // 0x0
    int divertType;     // 0x4
    int activate;       // 0x8
    QString number;     // 0xc
    int delay;          // 0x10
};

class CellularIfConstants
{
public:
    enum ClirStatus { ClirStatus_0 };
    enum SSError { SSError_0 };
};

#endif
