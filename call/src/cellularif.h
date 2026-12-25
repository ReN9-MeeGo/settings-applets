#ifndef CELLULARIF_H
#define CELLULARIF_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <CellularQt/SupplementaryServices>
#include <QObject>
#include <QString>
#include "cellularaction.h"

using namespace Cellular;

class CellularIf : public QObject    // sizeof 0x20
{
    Q_OBJECT

public:
    explicit CellularIf(QObject *);
    virtual ~CellularIf();

signals:
    void callForwardingCheckComplete(CellularAction::DivertType, bool, QString, int, bool);
    void callForwardingActivateComplete(bool);
    void callForwardingCancelComplete(bool);
    void callBarringCheckComplete(bool, bool);
    void callBarringActivateComplete(bool);
    void callBarringCancelComplete(bool);
    void callWaitingCheckComplete(bool, bool);
    void callWaitingActivateComplete(bool);
    void callWaitingCancelComplete(bool);
    void clirCheckComplete(CellularIfConstants::ClirStatus, CellularIfConstants::SSError);
    void clipCheckComplete(bool, CellularIfConstants::SSError);
    void errorOccured(QString);
    void checkFailed();
    void requeueCellularAction();

private slots:
    void handleAction();
    void cellularCallForwardingCheckComplete(SupplementaryServices::DivertServiceList list, SupplementaryServices::Error error);
    void cellularCallForwardingChangeComplete(SupplementaryServices::Error error);
    void cellularCallWaitingCheckComplete(SupplementaryServices::BasicServiceList list, SupplementaryServices::Error error);
    void cellularCallWaitingChangeComplete(SupplementaryServices::Error error);
    void cellularClirCheckComplete(SupplementaryServices::ClirStatus clirStatus, SupplementaryServices::Error error);
    void cellularClipCheckComplete(bool result, SupplementaryServices::Error error);

public:
    void handleAction(CellularAction);    // ?
    void handleError(Cellular::SupplementaryServices::Error);    // ?
    void mapDivertType();    // ?
    void mapDivertType(CellularAction::DivertType);    // ?
    void mapClirStatus(Cellular::SupplementaryServices::ClirStatus);    // ?
    void mapSSError(Cellular::SupplementaryServices::Error);    // ?
    void tryLater(Cellular::SupplementaryServices::Error);    // ?
    void simulateError(Cellular::SupplementaryServices::Error);    // ?

private:
    // members: see notes
};

#endif
