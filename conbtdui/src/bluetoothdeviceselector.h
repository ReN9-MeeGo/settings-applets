#ifndef BLUETOOTHDEVICESELECTOR_H
#define BLUETOOTHDEVICESELECTOR_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QList>
#include <QObject>
#include <QVariant>

namespace ConnUi {

class BluetoothDevice;
class ConnectivityDialogServerInterface;

class BluetoothDeviceSelector : public QObject
{
    Q_OBJECT

public:
    explicit BluetoothDeviceSelector(ConnectivityDialogServerInterface *);
    virtual ~BluetoothDeviceSelector();

signals:
    void deviceSelected(const BluetoothDevice &device);
    void dialogCanceled();

public slots:
    void setPending(bool state);
    void cancelSelectionSheet();

public:
    void startSelection(QList<QVariant> &);    // ?
    void isPending();    // ?
    void isSelectionSheetInSwitcher() const;    // ?

private:
    // members: see notes
};

}

#endif
