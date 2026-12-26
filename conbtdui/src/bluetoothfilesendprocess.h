#ifndef BLUETOOTHFILESENDPROCESS_H
#define BLUETOOTHFILESENDPROCESS_H

#include "bluetoothdevice.h"
#include <QObject>
#include <QString>
#include <QStringList>

namespace ConnUi {

class BluetoothDevice;
class ConnectivityDialogServerInterface;

class BluetoothFileSendProcessPrivate;

class BluetoothFileSendProcess : public QObject    // sizeof 0xc
{
    Q_OBJECT
    Q_PROPERTY(QStringList fileNames READ fileNames)
    Q_PROPERTY(BluetoothDevice destination READ destination WRITE setDestination)
    Q_PROPERTY(int transferSpeed READ transferSpeed)
    Q_PROPERTY(qulonglong transferedBytes READ transferedBytes)
    Q_PROPERTY(qulonglong totalBytes READ totalBytes)
    Q_PROPERTY(int transferedFiles READ transferedFiles)
    Q_PROPERTY(int totalFiles READ totalFiles)
    Q_PROPERTY(QString currentFile READ currentFile)

public:
    BluetoothFileSendProcess(ConnectivityDialogServerInterface *dialogServer, QObject *parent);
    virtual ~BluetoothFileSendProcess();

signals:
    void progress();
    void finished();
    void error(const QString &error);

public slots:
    bool start();
    void cancel();

public:
    void addFiles(const QStringList &files);
    void addFile(const QString &file);
    QStringList fileNames() const;
    BluetoothDevice destination() const;
    void setDestination(const BluetoothDevice &device);
    void setNfcTransfer(bool nfcTransfer);
    QString currentFile() const;
    int totalFiles() const;
    int transferedFiles() const;
    qulonglong totalBytes() const;
    qulonglong transferedBytes() const;
    int transferSpeed() const;

private:
    Q_DECLARE_PRIVATE(BluetoothFileSendProcess)
    BluetoothFileSendProcessPrivate *d_ptr;    // 0x8
};

}

#endif
