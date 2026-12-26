#ifndef BLUETOOTHPAIRINGPROCESS_H
#define BLUETOOTHPAIRINGPROCESS_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>

namespace ConnUi {

class BluetoothDevice;
class ConnectivityDialogServerInterface;

class BluetoothPairingProcessPrivate;

class BluetoothPairingProcess : public QObject    // sizeof 0xc
{
    Q_OBJECT
    Q_PROPERTY(bool finished READ isFinished)
    Q_PROPERTY(bool errorNotification READ isErrorNotification WRITE setErrorNotification)
    Q_PROPERTY(bool autoTrusted READ isAutoTrusted WRITE setAutoTrusted)
    Q_PROPERTY(bool autoConnected READ isAutoConnected WRITE setAutoConnected)
    Q_PROPERTY(bool ignoreLegacyPairing READ isIgnoreLegacyPairing WRITE setIgnoreLegacyPairing)
    Q_PROPERTY(QString pinCode READ pinCode WRITE setPinCode)

public:
    explicit BluetoothPairingProcess(QObject *);
    virtual ~BluetoothPairingProcess();

signals:
    void started();
    void finished();

public slots:
    void start(const BluetoothDevice &device);

public:
    void setPinCode(const QString &);
    void error() const;    // ?
    void setDialogServer(ConnectivityDialogServerInterface *);
    bool isIgnoreLegacyPairing() const;
    void setIgnoreLegacyPairing(bool);
    void setAutoConnected(bool);
    bool isAutoConnected() const;
    void setAutoTrusted(bool);
    bool isAutoTrusted() const;
    QString pinCode() const;
    void setErrorNotification(bool);
    bool isErrorNotification() const;
    bool isPairing() const;
    bool isFinished() const;

private:
    Q_DECLARE_PRIVATE(BluetoothPairingProcess)
    BluetoothPairingProcessPrivate *d_ptr;
};

}

#endif
