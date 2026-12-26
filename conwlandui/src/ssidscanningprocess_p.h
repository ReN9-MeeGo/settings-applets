#ifndef SSIDSCANNINGPROCESS_P_H
#define SSIDSCANNINGPROCESS_P_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QList>
#include <QObject>
#include <QString>
#include <QVariant>

namespace ConnUi {

class SSIDScanningProcess;

class SSIDScanningProcessPrivate : public QObject    // sizeof 0x20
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

private:
    // members: see notes
};

}

#endif
