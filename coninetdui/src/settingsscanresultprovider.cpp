#include "settingsscanresultprovider.h"
#include "connectivitysettings.h"
#include <QStringList>

namespace ConnUi {

void SettingsScanResultProvider::valueChanged(const QString &key)
{
    QStringList parts = key.split("/");
    if (parts.count() > 1) {
        QString id = parts[0];
        InternetAccessPoint iap = factory.create(id);
        if (!iap.isValid()) {
            emit resultExpired(id);
            return;
        }
        QVariant temporary = iap.property("temporary");
        if (temporary.isValid() && temporary.toBool()) {
            return;
        }
        emit resultUpdated(ScanResult(iap));
    }
}

void SettingsScanResultProvider::scanStarted()
{
    emit started();
    QList<InternetAccessPoint> iaps;
    factory.getAccessPoints(iaps);
    foreach (const InternetAccessPoint &iap, iaps) {
        if (!iap.isValid()) {
            continue;
        }
        QVariant temporary = iap.property("temporary");
        if (temporary.isValid() && temporary.toBool()) {
            continue;
        }
        emit resultUpdated(ScanResult(iap));
    }
    emit completed();
}

SettingsScanResultProvider::SettingsScanResultProvider(QObject *parent)
    : ScanResultProvider(parent)
{
    settings = new ConnectivitySettings(ConnectivitySettings::Connection);
    connect(settings, SIGNAL(valueChanged(QString)), this, SLOT(valueChanged(QString)));
}

SettingsScanResultProvider::~SettingsScanResultProvider()
{
    delete settings;
}

void SettingsScanResultProvider::scanStopped()
{
}

}
