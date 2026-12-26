#ifndef SIMCHECKER_H
#define SIMCHECKER_H

#include <CellularQt/SIM>
#include <QObject>

class MceIf;

using namespace Cellular;
using namespace Cellular::SIM;

class SimChecker : public QObject    // sizeof 0x10
{
    Q_OBJECT

public:
    // the names are guesses, the values are not
    enum Status {
        Unknown = -1,
        NoSim = 0,
        CodeRequired = 1,
        Ready = 2,
        SimLocked = 3,
        Rejected = 4,
        NotReady = 5,
        Offline = 6
    };

    explicit SimChecker(QObject *parent = 0);
    virtual ~SimChecker() {}

    SimChecker::Status simStatus();
    bool isCalling();

signals:
    void statusChange(SimChecker::Status s);
    void callingChanged(bool calling);

private slots:
    void statusComplete(SIMStatus::Status s);
    void statusChanged(SIMStatus::Status s);
    void offlineChanged(bool offline);

private:
    MceIf *m_mceIf;                // 0x8
    SIMStatus::Status m_status;    // 0xc, -1 until known
};

#endif
