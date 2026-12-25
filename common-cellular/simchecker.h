#ifndef SIMCHECKER_H
#define SIMCHECKER_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <CellularQt/SIM>
#include <QObject>

using namespace Cellular;
using namespace Cellular::SIM;

class SimChecker : public QObject    // sizeof 0x10
{
    Q_OBJECT

public:
    enum Status { Status_0 };    // values unknown

public:
    explicit SimChecker(QObject *);
    virtual ~SimChecker() {}

signals:
    void statusChange(SimChecker::Status s);
    void callingChanged(bool calling);

private slots:
    void statusComplete(SIMStatus::Status s);
    void statusChanged(SIMStatus::Status s);
    void offlineChanged(bool offline);

public:
    void simStatus();    // ?
    void isCalling();    // ?

private:
    // members: see notes
};

#endif
