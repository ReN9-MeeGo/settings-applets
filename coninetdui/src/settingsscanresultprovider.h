#ifndef SETTINGSSCANRESULTPROVIDER_H
#define SETTINGSSCANRESULTPROVIDER_H

#include <QObject>
#include <QString>
#include "internetaccesspointfactory.h"
#include "scanresultprovider.h"

namespace ConnUi {

class ConnectivitySettings;

class SettingsScanResultProvider : public ScanResultProvider    // sizeof 0x1c
{
    Q_OBJECT

public:
    explicit SettingsScanResultProvider(QObject *);
    virtual ~SettingsScanResultProvider();

protected:
    virtual void scanStarted();
    virtual void scanStopped();

private slots:
    void valueChanged(const QString &key);

private:
    InternetAccessPointFactory factory;    // 0xc
    ConnectivitySettings *settings;    // 0x18
};

}

#endif
