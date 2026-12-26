#ifndef NFCBLUETOOTHHANDOVERINFO_P_H
#define NFCBLUETOOTHHANDOVERINFO_P_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>
#include <QVariant>

namespace ConnUi {

class BluetoothDevice;

class NfcBluetoothHandoverInfoPrivate : public QObject    // sizeof 0x38
{
    Q_OBJECT

public:
    explicit NfcBluetoothHandoverInfoPrivate(const QVariant &);
    virtual ~NfcBluetoothHandoverInfoPrivate();

public slots:
    bool startCreatingDevice();
    void deviceCreated(const BluetoothDevice &newDevice);
    void deviceCreationFailed(const QString &reason);

private:
    // members: see notes
};

}

#endif
