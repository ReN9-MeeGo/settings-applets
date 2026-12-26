#ifndef INTERNETSTATUSWIDGET_P_H
#define INTERNETSTATUSWIDGET_P_H

#include <QObject>
#include <QString>
#include "internetaccesspoint.h"

class MImageWidget;
class MLabel;
class MLinearLayoutPolicy;
class MProgressIndicator;

namespace ConnUi {

class ConnectionWatcher;
class ConnectivitySettings;
class InetSettingsModel;
class InternetStatisticsReporter;
class OfflineMode;

class InternetStatusWidgetPrivate : public QObject    // sizeof 0x54
{
    Q_OBJECT

public:
    explicit InternetStatusWidgetPrivate(QObject *);
    virtual ~InternetStatusWidgetPrivate();

public slots:
    void updateIcon();
    void updateNameLabel();
    void connecting(const InternetAccessPoint &);
    void disconnected(const InternetAccessPoint &);
    void connected(const InternetAccessPoint &);
    void valueChanged(const QString &);
    void statistics(uint, int, uint, uint);
    void clearWidgets();
    void updateStatusReporter();
    void connectionStatusTimeout();

private:
    friend class InternetStatusWidget;

    MLabel *nameLabel;
    MLabel *statusLabel;
    MImageWidget *icon;
    MProgressIndicator *spinner;
    ConnectionWatcher *watcher;
    ConnectivitySettings *iapSettings;
    OfflineMode *offlineMode;
    InternetStatisticsReporter *reporter;
    InetSettingsModel *settingsModel;
    InternetAccessPoint iap;
    int signalStrength;
    bool displayed;
    bool isConnecting;
    MLinearLayoutPolicy *iconPolicy;
    MLinearLayoutPolicy *spinnerPolicy;
    MLinearLayoutPolicy *singleLinePolicy;
    MLinearLayoutPolicy *twoLinePolicy;
    bool timedOut;
};

}

#endif
