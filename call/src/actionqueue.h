#ifndef ACTIONQUEUE_H
#define ACTIONQUEUE_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <QQueue>
#include <QString>
#include "cellularaction.h"

class MWidget;

class ActionQueue : public QObject    // sizeof 0x34
{
    Q_OBJECT

public:
    explicit ActionQueue(MWidget *);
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
    void *unknown_8;                    // 0x8
    QQueue<CellularAction> member_c;    // 0xc
    void *unknown_10[3];                // 0x10
    QString member_1c;                  // 0x1c
    void *unknown_20[2];                // 0x20
    QQueue<QString> member_28;          // 0x28
    QString member_2c;                  // 0x2c
    void *unknown_30;                   // 0x30
    // members: see notes
};

#endif
