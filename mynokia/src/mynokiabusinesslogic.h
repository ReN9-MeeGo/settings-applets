#ifndef MYNOKIABUSINESSLOGIC_H
#define MYNOKIABUSINESSLOGIC_H

#include <QObject>
#include <QString>
#include <qsystemnetworkinfo.h>

class PhoneActivation;
namespace MeeGo { class QmDeviceMode; }

//! State of the My Nokia subscription and the SMS that changes it.
class MyNokiaBusinessLogic : public QObject // sizeof 0x18
{
    Q_OBJECT

public:
    MyNokiaBusinessLogic();
    ~MyNokiaBusinessLogic();

    bool isSupported();
    bool isSubscribed();
    bool simAvailable();

public slots:
    void setSubscribed(bool Subscribed);

signals:
    void changed();
    void smsSentFinished(bool success);
    void networkModeChanged(bool success);

private slots:
    void smsSent(bool success, QString error);
    void networkModeChanged(QString mnc);
    void offlineStateChanged();

private:
    int unused;                                     // 0x8, never used
    PhoneActivation *phoneActivation;               // 0xc
    QtMobility::QSystemNetworkInfo *networkInfo;    // 0x10
    MeeGo::QmDeviceMode *deviceMode;                // 0x14
};

#endif
