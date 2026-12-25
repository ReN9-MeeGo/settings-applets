#ifndef CELLULARIF_H
#define CELLULARIF_H

#include <CellularQt/SupplementaryServices>
#include <QObject>
#include <QString>
#include "cellularaction.h"

using namespace Cellular;

// runs one CellularAction at a time on the modem
class CellularIf : public QObject    // sizeof 0x20
{
    Q_OBJECT

public:
    explicit CellularIf(QObject *parent = 0);
    virtual ~CellularIf();

    void handleAction(CellularAction action);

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

private:
    bool handleError(Cellular::SupplementaryServices::Error error);
    Cellular::SupplementaryServices::DivertServiceCode mapDivertType();
    static Cellular::SupplementaryServices::DivertServiceCode mapDivertType(CellularAction::DivertType type);
    static CellularIfConstants::ClirStatus mapClirStatus(Cellular::SupplementaryServices::ClirStatus status);
    static CellularIfConstants::SSError mapSSError(Cellular::SupplementaryServices::Error error);
    bool tryLater(Cellular::SupplementaryServices::Error error);
    Cellular::SupplementaryServices::Error simulateError(Cellular::SupplementaryServices::Error error);

    SupplementaryServices *m_services;    // 0x8
    CellularAction m_action;              // 0xc
};

#endif
