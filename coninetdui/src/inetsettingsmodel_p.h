#ifndef INETSETTINGSMODEL_P_H
#define INETSETTINGSMODEL_P_H

#include <radiostate.h>
#include <QList>
#include <QObject>
#include <QString>

namespace ConnUi {

class ConnectivitySettings;
class InetSettingsModel;

class InetSettingsModelPrivate : public QObject    // sizeof 0x20
{
    Q_OBJECT

public:
    InetSettingsModelPrivate();
    virtual ~InetSettingsModelPrivate();

public slots:
    void valueChanged(const QString &key);
    void internetEnabledChanged(bool enabled);

private:
    friend class InetSettingsModel;
    static int refCount;
    static InetSettingsModelPrivate *globalInstance;

    ConnectivitySettings *networkSettings;
    ConnectivitySettings *wlanSettings;
    QList<InetSettingsModel *> models;
    RadioState wlanState;
};

}

#endif
