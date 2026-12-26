#ifndef BLUETOOTHFILESENDPROCESS_P_H
#define BLUETOOTHFILESENDPROCESS_P_H

#include <QObject>
#include <QStringList>
#include <QTime>

class QDBusPendingCallWatcher;
class QTemporaryFile;

namespace ConnUi {

class BluetoothDevice;
class BluetoothFileSendProcess;
class BluetoothObexAgent;
class BluetoothTransferTracker;
class ConnectivityDialogServerInterface;

class BluetoothFileSendProcessPrivate : public QObject    // sizeof 0x70
{
    Q_OBJECT

public:
    explicit BluetoothFileSendProcessPrivate(BluetoothFileSendProcess *process);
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

public:
    ConnectivityDialogServerInterface *dialogServer;    // 0x8
    BluetoothFileSendProcess *process;                  // 0xc
    BluetoothDevice *destination;                       // 0x10
    QStringList files;                                  // 0x14
    QDBusPendingCallWatcher *sendCall;                  // 0x18
    BluetoothObexAgent *agent;                          // 0x1c
    bool canceled;                                      // 0x20
    qulonglong currentBytes;                            // 0x28
    qulonglong currentTotal;                            // 0x30
    qulonglong completedBytes;                          // 0x38
    qulonglong totalBytes;                              // 0x40
    QTime speedTimer;                                   // 0x48
    int speed;                                          // 0x4c
    int completedFiles;                                 // 0x50
    int totalFiles;                                     // 0x54
    QString currentFile;                                // 0x58
    QString currentTransfer;                            // 0x5c
    BluetoothTransferTracker *tracker;                  // 0x60
    QList<QTemporaryFile *> temporaryFiles;             // 0x64
    bool nfcTransfer;                                   // 0x68
};

}

#endif
