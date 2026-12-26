#include "bluetoothdeviceselector.h"
#include "bluetoothdeviceselector_p.h"
#include "bluetoothadapter.h"
#include "bluetoothdeviceselectionsheet.h"
#include "bluetoothpairingprocess.h"
#include "switchbluetoothonconfirmation.h"
#include <MMessageBox>
#include <QDebug>
#include <connectivitydialogserverinterface.h>
#include <offlinemode.h>

namespace ConnUi {

bool BluetoothDeviceSelector::startSelection(QVariantList &request)
{
    qDebug() << Q_FUNC_INFO << request;
    d_ptr->request.clear();
    d_ptr->request = request;
    if (!d_ptr->adapter->isPowered()) {
        OfflineMode offlineMode;
        if (offlineMode.currentStatus() == OfflineMode::On) {
            Q_D(BluetoothDeviceSelector);
            d->confirmation = new SwitchBluetoothOnConfirmation;
            connect(d_ptr->confirmation, SIGNAL(accepted()), d_ptr, SLOT(bluetoothOnDialogAccepted()));
            connect(d_ptr->confirmation, SIGNAL(rejected()), d_ptr, SLOT(bluetoothOnDialogRejected()));
            d_ptr->dialogServer->showDialog(d_ptr->confirmation);
        } else {
            qWarning() << "Just set power on bt adapter!";
            if (!d_ptr->adapter) {
                return false;
            }
            d_ptr->adapter->setPowered(true);
            d_ptr->processRequest();
        }
    } else {
        d_ptr->processRequest();
    }
    return true;
}

void BluetoothDeviceSelectorPrivate::bluetoothOnDialogAccepted()
{
    if (adapter) {
        adapter->setPowered(true);
    }
    processRequest();
    if (sheet) {
        sheet->setScanFinished(false);
    }
}

// NONMATCHING: registers in the service class loop (bisim equal)
void BluetoothDeviceSelectorPrivate::processRequest()
{
    QString majorClass = request[0].toString();
    QString minorClass = request[1].toString();
    QStringList services = request[2].toStringList();
    QString bonding = request[3].toString();
    QVariantMap filter;
    if (!majorClass.isEmpty() && !minorClass.isEmpty()) {
        unsigned int classOfDevice = 0;
        if (!BluetoothDeviceInfoUtils::classOfDeviceStrToInt(classOfDevice, majorClass, minorClass)) {
            qWarning("***CoD not found!");
        } else {
            filter.insert("classOfDevice", classOfDevice);
        }
    } else if (!majorClass.isEmpty() && minorClass.isEmpty()) {
        BluetoothDevice::MajorClass major = BluetoothDeviceInfoUtils::stringToMajorClass(majorClass);
        filter.insert("majorClass", major);
    }
    QMap<QString, BluetoothDevice::ServiceClass> serviceClasses = BluetoothDeviceInfoUtils::serviceClassMap();
    QStringList uuids;
    if (!services.isEmpty()) {
        int serviceClass = 0;
        foreach (const QString &service, services) {
            if (!serviceClasses.contains(service)) {
                QStringList names = BluetoothDeviceInfoUtils::uuidsToProfileNames(QStringList(service));
                if (names.isEmpty()) {
                    qWarning("Invalid service class: \"%s\"", service.toAscii().data());
                    serviceClass |= BluetoothDevice::AllServiceClasses;
                    break;
                }
                uuids.append(service);
            } else {
                serviceClass |= serviceClasses[service];
            }
        }
        filter.insert("serviceClass", serviceClass);
        if (!uuids.isEmpty()) {
            filter.insert("uuids", uuids);
        }
    }
    bondingMode = BluetoothDeviceInfoUtils::stringToBondingMode(bonding);
    if (bondingMode == BluetoothDeviceInfoUtils::SpecialBonding) {
        QString address = BluetoothDeviceInfoUtils::bluetoothAddressFromString(bonding);
        if (address.isEmpty()) {
            qWarning("Special bonding requested without Bluetooth address");
            emit selector->dialogCanceled();
            return;
        }
        QVariantMap properties;
        properties["Address"] = address;
        properties["LegacyPairing"] = false;
        device = BluetoothDevice(properties);
        startPairing();
        return;
    }
    sheet = new BluetoothDeviceSelectionSheet(adapter, filter);
    sheet->setPending(pending);
    dialogServer->showDialog(sheet);
    if (confirmation) {
        dialogServer->hideDialog(confirmation);
        confirmation = 0;
    }
    connect(sheet, SIGNAL(rejected()), this, SLOT(sheetCanceled()));
    connect(sheet, SIGNAL(deviceSelectionFinished(BluetoothDevice)), this,
            SLOT(deviceSelectionFinished(BluetoothDevice)));
}

void BluetoothDeviceSelectorPrivate::deviceSelectionFinished(const BluetoothDevice &device)
{
    if (device.isBlocked()) {
        MMessageBox question(qtTrId("qtn_conn_bt_remove_block_q"),
                             qtTrId("qtn_conn_bt_remove_block_i").arg(device.name()),
                             M::YesButton | M::NoButton);
        question.exec();
        if (question.result() == M::OkButton) {
            BluetoothDevice(device).setBlocked(false);
        }
    } else if (adapter) {
        this->device = device;
        switch (bondingMode) {
        case BluetoothDeviceInfoUtils::NoBonding:
            emit selector->deviceSelected(device);
            break;
        case BluetoothDeviceInfoUtils::RequireBonding:
            if (device.isPaired()) {
                emit selector->deviceSelected(device);
            } else {
                startPairing();
            }
            break;
        case BluetoothDeviceInfoUtils::ForceBonding:
            if (device.isPaired()) {
                adapter->removeDevice(device);
            }
            startPairing();
            break;
        default:
            qWarning("Wrong bonding mode in BluetoothDeviceSelectorPrivate");
            break;
        }
    }
    dialogServer->hideDialog(sheet);
    sheet = 0;
}

void BluetoothDeviceSelectorPrivate::pairingFinished()
{
    BluetoothPairingProcess *process = qobject_cast<BluetoothPairingProcess *>(sender());
    if (!process) {
        qWarning("BluetoothDeviceSelector: pairingFinished() without pairing process!");
        return;
    }
    if (process->error().isEmpty()) {
        emit selector->deviceSelected(device);
    } else {
        qWarning("BluetoothDeviceSelector: pairing failed: %s", process->error().toUtf8().constData());
        emit selector->dialogCanceled();
    }
    process->deleteLater();
}

BluetoothDeviceSelector::BluetoothDeviceSelector(ConnectivityDialogServerInterface *dialogServer)
    : d_ptr(new BluetoothDeviceSelectorPrivate(this, dialogServer))
{
}

BluetoothDeviceSelectorPrivate::BluetoothDeviceSelectorPrivate(BluetoothDeviceSelector *selector,
                                                               ConnectivityDialogServerInterface *dialogServer)
    : selector(selector),
      dialogServer(dialogServer),
      confirmation(0),
      adapter(BluetoothAdapter::defaultAdapter()),
      sheet(0),
      pending(false)
{
}

void BluetoothDeviceSelectorPrivate::startPairing()
{
    if (!adapter) {
        emit selector->dialogCanceled();
        return;
    }
    BluetoothPairingProcess *process = new BluetoothPairingProcess(this);
    process->setErrorNotification(true);
    process->setDialogServer(dialogServer);
    connect(process, SIGNAL(finished()), this, SLOT(pairingFinished()));
    process->start(device);
}

BluetoothDeviceSelectorPrivate::~BluetoothDeviceSelectorPrivate()
{
    delete adapter;
}

void BluetoothDeviceSelectorPrivate::bluetoothOnDialogRejected()
{
    dialogServer->hideDialog(confirmation);
    confirmation = 0;
    emit selector->dialogCanceled();
}

void BluetoothDeviceSelectorPrivate::sheetCanceled()
{
    dialogServer->hideDialog(sheet);
    sheet = 0;
    emit selector->dialogCanceled();
}

BluetoothDeviceSelector::~BluetoothDeviceSelector()
{
    delete d_ptr;
    d_ptr = 0;
}

void BluetoothDeviceSelector::setPending(bool state)
{
    d_ptr->pending = state;
    if (!d_ptr->sheet) {
        qWarning("Sheet not set! Unable to change the state!");
        return;
    }
    d_ptr->sheet->setPending(state);
}

bool BluetoothDeviceSelector::isPending()
{
    if (!d_ptr->sheet) {
        qWarning("Sheet not set! Unable to get the state!");
        return false;
    }
    return d_ptr->sheet->isPending();
}

bool BluetoothDeviceSelector::isSelectionSheetInSwitcher() const
{
    if (!d_ptr->sheet) {
        qWarning("Sheet not set!");
        return false;
    }
    return d_ptr->sheet->isInSwitcher();
}

void BluetoothDeviceSelector::cancelSelectionSheet()
{
    if (!d_ptr->sheet) {
        qWarning("Sheet not set! Unable to cancel the sheet!");
        return;
    }
    d_ptr->sheet->done(false);
}

}
