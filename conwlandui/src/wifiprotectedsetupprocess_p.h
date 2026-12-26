#ifndef WIFIPROTECTEDSETUPPROCESS_P_H
#define WIFIPROTECTEDSETUPPROCESS_P_H

#include "wifiprotectedsetupprocess.h"
#include <QObject>
#include <QString>
#include <QStringList>

class QFinalState;
class QState;
class QStateMachine;
class QTimer;

namespace ConnUi {

class ConnectionModel;
class ConnectionProcess;
class ConnectionWatcher;

class WifiProtectedSetupProcessPrivate : public QObject
{
    Q_OBJECT

public:
    WifiProtectedSetupProcessPrivate(WifiProtectedSetupProcess *, QString);
    virtual ~WifiProtectedSetupProcessPrivate();

signals:
    void configured();
    void error();
    void connectionSelected();
    void wpsTimeoutSignal();

public slots:
    void start();
    void eapSuccess(const QStringList &iapIds);
    void scanCompleted();
    void connectionFinished();
    void errorHappened();
    void cleanup();
    void updateSeconds();
    void wpsTimeout();

public:
    int unused;    // only set to 0
    QString iapId;
    WifiProtectedSetupProcess *q_ptr;
    WifiProtectedSetupProcess::Method method;
    QString pinCode;
    QString errorMessage;
    QStringList iapIds;
    ConnectionModel *connectionModel;
    ConnectionProcess *connectionProcess;
    ConnectionWatcher *watcher;
    QTimer *wpsTimer;
    QTimer *secondsTimer;
    QTimer *scanDelayTimer;
    int seconds;
    QStateMachine *machine;
    QState *initialState;
    QState *waitingState;
    QState *configuredState;
    QState *scanDelayState;
    QState *scanningState;
    QState *scannedState;
    QState *connectingState;
    QFinalState *finishedState;
    QFinalState *errorState;
    WifiProtectedSetupProcess::State state;
};

}

#endif
