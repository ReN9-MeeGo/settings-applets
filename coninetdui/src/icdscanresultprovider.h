#ifndef ICDSCANRESULTPROVIDER_H
#define ICDSCANRESULTPROVIDER_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QList>
#include <QObject>
#include <QString>
#include <QVariant>
#include "scanresultprovider.h"

namespace ConnUi {

class IcdScanResultProvider : public ScanResultProvider    // sizeof 0x3c
{
    Q_OBJECT

public:
    IcdScanResultProvider(const QString &, QObject *);
    explicit IcdScanResultProvider(QObject *);
    virtual ~IcdScanResultProvider();
    virtual void scanStarted();    // ?
    virtual void scanStopped();    // ?

private slots:
    void signalReceived(const QString &interface, const QString &signal, const QList<QVariant> &args);
    void callReply(const QString &method, const QList<QVariant> &args, const QString &error);
    void scanTimeout();

public:
    void init();    // ?
    void checkScanCompleted();    // ?

private:
    // members: see notes
};

}

#endif
