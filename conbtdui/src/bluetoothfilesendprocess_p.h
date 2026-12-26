#ifndef BLUETOOTHFILESENDPROCESS_P_H
#define BLUETOOTHFILESENDPROCESS_P_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>

class QDBusPendingCallWatcher;

namespace ConnUi {

class BluetoothFileSendProcess;

class BluetoothFileSendProcessPrivate : public QObject    // sizeof 0x70
{
    Q_OBJECT

public:
    explicit BluetoothFileSendProcessPrivate(BluetoothFileSendProcess *);
    virtual ~BluetoothFileSendProcessPrivate();

public slots:
    bool start();
    void cancel();
    void authorizationRequested(const QString &transfer, const QString &name, const QString &mimeType, qulonglong length, int time);
    void progress(const QString &transfer, qulonglong transfered, qulonglong total);
    void complete(const QString &transfer);
    void error(const QString &transfer, const QString &error);
    void trackerCanceled();
    void callFinished(QDBusPendingCallWatcher *call);
    void removeTemporaryFiles();
    void obexClientServiceUnregistered(const QString &service);

private:
    // members: see notes
};

}

#endif
