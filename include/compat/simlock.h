#ifndef SIMLOCK_COMPAT_H
#define SIMLOCK_COMPAT_H

// libSimlockQt has no header in the SDK. Declared from its dynsym; only the values that celluid
// uses are known, their names are guesses.
#include <QObject>
#include <QString>

namespace simlock {

class SIMLockPrivate;

// sizeof 0xc (operator new in celluid)
class SIMLock : public QObject
{
    Q_OBJECT

public:
    enum SIMLockLevel { LevelAll = 7 };
    enum SIMLockStatus { StatusUnknown = -1 };
    enum SIMLockError {
        NoError = 0,
        WrongPassword = 4,
        NotLocked = 5,
        TimerNotElapsed = 8
    };

    SIMLock(QObject *parent = 0);
    ~SIMLock();
    bool isValid() const;

public Q_SLOTS:
    void simLockStatus();
    void simLockUnlock(SIMLock::SIMLockLevel level, const QString &code);
    void simLockAttempts();

Q_SIGNALS:
    void simLockStatusComplete(SIMLock::SIMLockStatus status, SIMLock::SIMLockError error);
    void simLockUnlockComplete(SIMLock::SIMLockError error);
    void simLockAttemptsComplete(SIMLock::SIMLockError error, int actual, int max);

private:
    SIMLockPrivate *d;
};

}

#endif
