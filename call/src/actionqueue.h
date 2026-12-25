#ifndef ACTIONQUEUE_H
#define ACTIONQUEUE_H

#include <QObject>
#include <QQueue>
#include <QString>
#include "cellularaction.h"

class CellularIf;
class MWidget;
class NetworkChecker;

// queues the requests to the modem and shows their errors
class ActionQueue : public QObject    // sizeof 0x34
{
    Q_OBJECT

public:
    explicit ActionQueue(MWidget *parent = 0);
    virtual ~ActionQueue() {}

signals:
    void queueProcessed();
    void forwardingCheckComplete(CellularAction::DivertType, bool, const QString &, int, bool);
    void forwardingActivateComplete(bool, CellularAction);
    void forwardingCancelComplete(bool, CellularAction);
    void waitingCheckComplete(bool, bool);
    void waitingActivateComplete(bool);
    void waitingCancelComplete(bool);
    void clirCheckComplete(CellularIfConstants::ClirStatus clirStatus, CellularIfConstants::SSError error);
    void clipCheckComplete(bool result, CellularIfConstants::SSError error);
    void barringCheckComplete(bool, bool);
    void barringActivateComplete(bool);
    void barringCancelComplete(bool);
    void errorOccured(QString);
    void checkFailed();

public slots:
    void initCellularIf();
    void clearQueue();
    void reset();
    void requeueCellularAction();
    void processQueue();
    void serviceCheckFailed();
    void showErrorNotification(const QString &error);
    void checkCallSettings();
    void checkDivert(CellularAction::DivertType);
    void checkConditionalDiverts();
    void setDivert(CellularAction::DivertType divertType, bool activate = false, const QString &number = "", int delay = 0);
    void setWaiting(bool activate);

private slots:
    void doForwardingCheckCompleted(CellularAction::DivertType, bool, const QString &, int, bool);
    void doForwardingActivateCompleted(bool);
    void doForwardingCancelCompleted(bool);
    void doWaitingCheckCompleted(bool, bool);
    void doWaitingActivateCompleted(bool);
    void doWaitingCancelCompleted(bool);
    void doClirCheckCompleted(CellularIfConstants::ClirStatus s, CellularIfConstants::SSError e);
    void doClipCheckCompleted(bool result, CellularIfConstants::SSError e);
    void doBarringCheckCompleted(bool, bool);
    void doBarringActivateCompleted(bool);
    void doBarringCancelCompleted(bool);
    void doInitStarted();
    void doInitFinished();
    void connectToPageAppearedSignal();
    void processErrorNotes();
    void doNetworkChanged(bool networkOn);
    bool canUpdate();
    void playSound();

private:
    CellularIf *m_cellular;             // 0x8
    QQueue<CellularAction> m_queue;     // 0xc
    CellularAction m_current;           // 0x10, type None when idle
    NetworkChecker *m_network;          // 0x24
    QQueue<QString> m_errors;           // 0x28
    QString m_currentError;             // 0x2c, in the banner now
    bool m_initializing;                // 0x30
    bool m_checkFailed;                 // 0x31, told when the first checks are done
};

#endif
