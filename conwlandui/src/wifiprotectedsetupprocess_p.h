#ifndef WIFIPROTECTEDSETUPPROCESS_P_H
#define WIFIPROTECTEDSETUPPROCESS_P_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>
#include <QStringList>

namespace ConnUi {

class WifiProtectedSetupProcess;

class WifiProtectedSetupProcessPrivate : public QObject    // sizeof 0x6c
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

private:
    // members: see notes
};

}

#endif
