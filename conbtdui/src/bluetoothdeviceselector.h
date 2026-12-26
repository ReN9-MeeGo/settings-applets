#ifndef BLUETOOTHDEVICESELECTOR_H
#define BLUETOOTHDEVICESELECTOR_H

#include <QList>
#include <QObject>
#include <QVariant>

namespace ConnUi {

class BluetoothDevice;
class ConnectivityDialogServerInterface;

class BluetoothDeviceSelectorPrivate;

class BluetoothDeviceSelector : public QObject    // sizeof 0xc
{
    Q_OBJECT

public:
    explicit BluetoothDeviceSelector(ConnectivityDialogServerInterface *dialogServer);
    virtual ~BluetoothDeviceSelector();

signals:
    void deviceSelected(const BluetoothDevice &device);
    void dialogCanceled();

public slots:
    void setPending(bool state);
    void cancelSelectionSheet();

public:
    bool startSelection(QVariantList &request);
    bool isPending();
    bool isSelectionSheetInSwitcher() const;

private:
    Q_DECLARE_PRIVATE(BluetoothDeviceSelector)
    BluetoothDeviceSelectorPrivate *d_ptr;    // 0x8
};

}

#endif
