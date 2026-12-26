#ifndef SCANRESULTPROVIDER_H
#define SCANRESULTPROVIDER_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include "scanresult.h"
#include <QObject>
#include <QString>

namespace ConnUi {

class ScanResult;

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

public:

private:
    // members: see notes
};

}

#endif
