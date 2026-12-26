#ifndef SETTINGSSCANRESULTPROVIDER_H
#define SETTINGSSCANRESULTPROVIDER_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>
#include "scanresultprovider.h"

namespace ConnUi {

class SettingsScanResultProvider : public ScanResultProvider    // sizeof 0x1c
{
    Q_OBJECT

public:
    explicit SettingsScanResultProvider(QObject *);
    virtual ~SettingsScanResultProvider();
    virtual void scanStarted();    // ?
    virtual void scanStopped();    // ?

private slots:
    void valueChanged(const QString &key);

private:
    // members: see notes
};

}

#endif
