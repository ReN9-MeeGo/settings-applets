#ifndef CELLULARACTION_H
#define CELLULARACTION_H

#include <QString>

// a supplementary service request; the names of the enum values are guesses
class CellularAction    // sizeof 0x14
{
public:
    enum Type {
        None = 0,
        Barring = 1,
        Divert = 2,
        Waiting = 3,
        Clir = 4,
        Clip = 5
    };
    enum Operation {
        Check = 0,
        Activate = 1,
        Cancel = 2
    };
    enum DivertType {
        NoDivert = -1,
        Unconditional = 0,
        Busy = 1,
        NoReply = 2,
        NotReachable = 3
    };

    CellularAction() :
        type(None), operation(Check), divertType(NoDivert), number(""), delay(0) {}
    CellularAction(Type t, Operation op, DivertType divert = NoDivert, const QString &num = "", int secs = 0) :
        type(t), operation(op), divertType(divert), number(num), delay(secs) {}

    // operation and delay keep their values
    void clear()
    {
        type = None;
        divertType = NoDivert;
        number.clear();
    }

    Type type;                // 0x0
    Operation operation;      // 0x4
    DivertType divertType;    // 0x8
    QString number;           // 0xc
    int delay;                // 0x10
};

// own copies of the enums of Cellular::SupplementaryServices, with the same values
class CellularIfConstants
{
public:
    enum ClirStatus {
        ClirUnknown = -1,
        ClirPermanent = 0,
        ClirOn = 1,
        ClirOff = 2
    };
    enum SSError {
        UnknownError = -1,
        Success = 0,
        Failure,
        NotProvisioned,
        WrongPassword,
        InvalidTelephoneNumber,
        OverridenError,
        Incompatibility,
        NotAvailable,
        TooManyPasswordAttempts,
        SubscriptionViolation,
        FixedDialNumbers,
        Busy,
        Suspended
    };
};

#endif
