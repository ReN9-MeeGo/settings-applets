#ifndef BLUETOOTHFILESENDPROCESS_H
#define BLUETOOTHFILESENDPROCESS_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include "bluetoothdevice.h"
#include <QObject>
#include <QString>
#include <QStringList>

namespace ConnUi {

class BluetoothDevice;
class ConnectivityDialogServerInterface;

class BluetoothFileSendProcess : public QObject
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
    BluetoothFileSendProcess(ConnectivityDialogServerInterface *, QObject *);
    virtual ~BluetoothFileSendProcess();

signals:
    void progress();
    void finished();
    void error(const QString &error);

public slots:
    bool start();
    void cancel();

public:
    void addFiles(const QStringList &);    // ?
    void addFile(const QString &);    // ?
    QStringList fileNames() const;
    BluetoothDevice destination() const;
    void setDestination(const BluetoothDevice &);
    void setNfcTransfer(bool);
    QString currentFile() const;
    int totalFiles() const;
    int transferedFiles() const;
    qulonglong totalBytes() const;
    qulonglong transferedBytes() const;
    int transferSpeed() const;

private:
    // members: see notes
};

}

#endif
