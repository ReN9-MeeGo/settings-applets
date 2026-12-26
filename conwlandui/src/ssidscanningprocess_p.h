#ifndef SSIDSCANNINGPROCESS_P_H
#define SSIDSCANNINGPROCESS_P_H

#include <QList>
#include <QObject>
#include <QString>
#include <QVariant>

class QTimer;

namespace ConnUi {

class DBusDispatcher;
class SSIDScanningProcess;

class SSIDScanningProcessPrivate : public QObject
{
    Q_OBJECT

public:
    explicit SSIDScanningProcessPrivate(SSIDScanningProcess *);
    virtual ~SSIDScanningProcessPrivate();

public slots:
    void sendScanRequest();

private slots:
    void callReply(const QString &method, const QList<QVariant> &args, const QString &err);
    void signalReceived(const QString &interface, const QString &signal, const QList<QVariant> &args);

public:
    SSIDScanningProcess *q_ptr;
    DBusDispatcher *dispatcher;
    QTimer *timer;
    int attempts;
    QString ssid;
    bool running;
};

}

#endif
