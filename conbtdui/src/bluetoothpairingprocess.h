#ifndef BLUETOOTHPAIRINGPROCESS_H
#define BLUETOOTHPAIRINGPROCESS_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>

namespace ConnUi {

class BluetoothDevice;
class ConnectivityDialogServerInterface;

class BluetoothPairingProcess : public QObject    // sizeof 0xc
{
    Q_OBJECT
    Q_PROPERTY(bool finished READ finished)
    Q_PROPERTY(bool errorNotification READ errorNotification WRITE setErrorNotification)
    Q_PROPERTY(bool autoTrusted READ autoTrusted WRITE setAutoTrusted)
    Q_PROPERTY(bool autoConnected READ autoConnected WRITE setAutoConnected)
    Q_PROPERTY(bool ignoreLegacyPairing READ ignoreLegacyPairing WRITE setIgnoreLegacyPairing)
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
    void isIgnoreLegacyPairing() const;    // ?
    void setIgnoreLegacyPairing(bool);
    void setAutoConnected(bool);
    void isAutoConnected() const;    // ?
    void setAutoTrusted(bool);
    void isAutoTrusted() const;    // ?
    QString pinCode() const;
    void setErrorNotification(bool);
    void isErrorNotification() const;    // ?
    void isPairing() const;    // ?
    void isFinished() const;    // ?

private:
    // members: see notes
};

}

#endif
