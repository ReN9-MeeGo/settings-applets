#ifndef ICDSCANRESULTPROVIDER_H
#define ICDSCANRESULTPROVIDER_H

#include <QList>
#include <QObject>
#include <QSet>
#include <QString>
#include <QTimer>
#include <QVariant>
#include "dbusdispatcher.h"
#include "scanresultprovider.h"

namespace ConnUi {

class IcdScanResultProvider : public ScanResultProvider    // sizeof 0x3c
{
    Q_OBJECT

public:
    IcdScanResultProvider(const QString &, QObject *);
    explicit IcdScanResultProvider(QObject *);
    virtual ~IcdScanResultProvider();

protected:
    virtual void scanStarted();
    virtual void scanStopped();

private slots:
    void signalReceived(const QString &interface, const QString &signal, const QList<QVariant> &args);
    void callReply(const QString &method, const QList<QVariant> &args, const QString &error);
    void scanTimeout();

private:
    void init();
    void checkScanCompleted();

    DBusDispatcher dispatcher;    // 0xc
    QTimer timer;    // 0x18
    QSet<QString> scannedTypes;    // 0x30
    QSet<QString> completedTypes;    // 0x34
    QString networkType;    // 0x38
};

}

#endif
