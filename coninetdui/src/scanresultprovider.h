#ifndef SCANRESULTPROVIDER_H
#define SCANRESULTPROVIDER_H

#include "scanresult.h"
#include <QObject>
#include <QString>

namespace ConnUi {

class ScanResultProviderPrivate;

class ScanResultProvider : public QObject
{
    Q_OBJECT

public:
    explicit ScanResultProvider(QObject *);
    virtual ~ScanResultProvider();

signals:
    void started();
    void completed();
    void resultUpdated(const ScanResult &result);
    void resultExpired(const ScanResult &result);
    void resultExpired(const QString &id);
    void error();

public slots:
    void start();
    void stop();
    void pause();
    void resume();

protected:
    virtual void scanStarted() = 0;
    virtual void scanStopped() = 0;

private:
    ScanResultProviderPrivate *d_ptr;    // 0x8
};

}

#endif
