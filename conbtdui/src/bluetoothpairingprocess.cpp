#include "bluetoothpairingprocess.h"
#include "bluetoothadapter.h"
#include "bluetoothagent.h"
#include "bluetoothconfirmationsheet.h"
#include "bluetoothconnectionmanager.h"
#include "bluetoothpairingprocesshandler.h"
#include "bluetoothpincodesheet.h"
#include <MLocale>
#include <QFile>
#include <connectivitydialogserverinterface.h>
#include <simpleinformationbanner.h>
#include <simplenotification.h>

namespace ConnUi {

// Headsets have a fixed PIN code, other devices get four random digits
static QString createPinCode(const BluetoothDevice &device)
{
    QString pinCode;
    if (device.majorClass() != BluetoothDevice::AudioVideo) {
        QFile file("/dev/urandom");
        if (file.open(QIODevice::ReadOnly)) {
            QByteArray bytes = file.read(4);
            if (bytes.size() == 4) {
                foreach (uchar byte, bytes) {
                    char digit = byte % 10 + '0';
                    pinCode.append(digit);
                }
            }
            file.close();
        }
    } else {
        pinCode = "0000";
    }
    return pinCode;
}

inline void BluetoothPairingProcessHandler::startPairing()
{
    emit process->started();
    adapter->startCreatingPairedDevice(device, agent);
    deviceCreationStarted = true;
}

class BluetoothPairingProcessPrivate
{
public:
    bool errorNotification;                               // 0x0
    ConnectivityDialogServerInterface *dialogServer;      // 0x4
    BluetoothPairingProcessHandler *handler;              // 0x8
    bool started;                                         // 0xc
    QString pinCode;                                      // 0x10
    bool autoTrusted;                                     // 0x14
    bool autoConnected;                                   // 0x15
    bool ignoreLegacyPairing;                             // 0x16
};

void BluetoothPairingProcessHandler::deviceCreationFailed(const QString &reason)
{
    if (autoPairing) {
        // the guessed PIN code was wrong: ask the user
        autoPairing = false;
        trusted = false;
        startLegacyPairing();
        return;
    }
    hideWindows();
    if (error.isEmpty()) {
        error = reason;
    }
    finished = true;
    emit process->finished();
    qWarning("Pairing failed, reason=%s", reason.toUtf8().constData());
    QString text;
    if (error == "org.bluez.Canceled") {
        return;
    }
    if (error == "org.bluez.Error.AuthenticationRejected") {
        text = qtTrId("qtn_conn_bt_pair_fail_auth_rejected");
    } else if (error == "org.bluez.Error.AuthenticationFailed") {
        text = qtTrId("qtn_conn_bt_pair_fail_auth_failed");
    } else if (error == "org.bluez.Error.AuthenticationTimeout") {
        text = qtTrId("qtn_conn_bt_pair_fail_timeout");
    } else if (error == "org.bluez.Error.RepeatedAttempts") {
        text = qtTrId("qtn_conn_bt_pair_fail_too_little_time");
    } else {
        text = qtTrId("qtn_conn_bt_pairing_failed");
    }
    if (process->isErrorNotification()) {
        SimpleNotification::show("x-nokia.bluetooth", QString(), text);
    } else {
        SimpleInformationBanner::show(text, "icon-m-bluetooth");
    }
}

void BluetoothPairingProcessHandler::confirmationRequested(const BluetoothDevice &device, uint passkey)
{
    if (device.address() != this->device.address()) {
        qWarning("Pairing device %s, but requested confirmation for %s", this->device.address().toUtf8().constData(),
                 device.address().toUtf8().constData());
        return;
    }
    requestType = ConfirmationRequest;
    showConfirmationSheet(passkey);
}

void BluetoothPairingProcessHandler::showConfirmationSheet(uint passkey, bool showPasskey)
{
    if (!confirmationSheet) {
        confirmationSheet = new BluetoothConfirmationSheet(device.name(), passkey, showPasskey);
        connect(confirmationSheet, SIGNAL(accepted()), this, SLOT(sheetFinished()));
        connect(confirmationSheet, SIGNAL(rejected()), this, SLOT(sheetFinished()));
        showWindow(confirmationSheet);
    }
}

void BluetoothPairingProcess::start(const BluetoothDevice &device)
{
    if (d_ptr->handler) {
        if (!d_ptr->handler->isFinished()) {
            qWarning("Pairing process is already ongoing, unable to restart it!");
            return;
        }
        delete d_ptr->handler;
        d_ptr->handler = 0;
    }
    d_ptr->started = true;
    d_ptr->handler = new BluetoothPairingProcessHandler(this, device, d_ptr->pinCode);
}

BluetoothPairingProcessHandler::BluetoothPairingProcessHandler(BluetoothPairingProcess *process,
                                                               const BluetoothDevice &device,
                                                               const QString &pinCode)
    : process(process),
      device(device),
      connectionManager(0),
      pinCodeSheet(0),
      confirmationSheet(0),
      requestType(NoRequest),
      pinCode(pinCode),
      deviceCreationStarted(false),
      finished(false),
      trusted(false),
      autoPairing(false)
{
    adapter = BluetoothAdapter::defaultAdapter();
    if (!adapter) {
        qWarning("Unable to get default adapter!");
        return;
    }
    agent = new BluetoothAgent(this);
    connect(agent, SIGNAL(pinCodeRequested(BluetoothDevice)), this, SLOT(pinCodeRequested(BluetoothDevice)));
    connect(agent, SIGNAL(passkeyRequested(BluetoothDevice)), this, SLOT(passkeyRequested(BluetoothDevice)));
    connect(agent, SIGNAL(confirmationRequested(BluetoothDevice, uint)),
            this, SLOT(confirmationRequested(BluetoothDevice, uint)));
    connect(agent, SIGNAL(cancel()), this, SLOT(cancel()));
    connect(adapter, SIGNAL(deviceCreated(BluetoothDevice)), this, SLOT(deviceCreated(BluetoothDevice)));
    connect(adapter, SIGNAL(deviceCreationFailed(QString)), this, SLOT(deviceCreationFailed(QString)));
    if (this->device.isLegacyPairing() && !process->isIgnoreLegacyPairing()) {
        if (!this->pinCode.isEmpty()) {
            startLegacyPairingWithProvidedPinCode();
        } else if (this->device.majorClass() == BluetoothDevice::AudioVideo
                   && this->device.name().startsWith("nokia", Qt::CaseInsensitive)) {
            startAutoPairing();
        } else {
            startLegacyPairing();
        }
    } else {
        startSspPairing();
    }
}

void BluetoothPairingProcessHandler::pinCodeRequested(const BluetoothDevice &device)
{
    if (device.address() != this->device.address()) {
        qWarning("Pairing device %s, but requested PIN code for %s", this->device.address().toUtf8().constData(),
                 device.address().toUtf8().constData());
        return;
    }
    if (!pinCode.isEmpty()) {
        agent->providePinCode(device, pinCode);
    } else if (autoPairing) {
        agent->providePinCode(device, "0000");
    } else {
        requestType = PinCodeRequest;
        if (pinCodeSheet) {
            agent->providePinCode(device, pinCodeSheet->pinCode());
        } else {
            showPinCodeSheet();
        }
    }
}

void BluetoothPairingProcessHandler::passkeyRequested(const BluetoothDevice &device)
{
    if (device.address() != this->device.address()) {
        qWarning("Pairing device %s, but requested passkey for %s", this->device.address().toUtf8().constData(),
                 device.address().toUtf8().constData());
        return;
    }
    requestType = PasskeyRequest;
    showPinCodeSheet();
}

void BluetoothPairingProcessHandler::startLegacyPairing()
{
    showPinCodeSheet();
    pinCodeSheet->setPinCode(createPinCode(device));
}

void BluetoothPairingProcessHandler::showPinCodeSheet()
{
    if (!pinCodeSheet) {
        BluetoothPinCodeEdit::BluetoothPasskeyType type = requestType == PasskeyRequest
            ? BluetoothPinCodeEdit::NumericPasskey : BluetoothPinCodeEdit::TextPasskey;
        pinCodeSheet = new BluetoothPinCodeSheet(device.name(), type);
        connect(pinCodeSheet, SIGNAL(accepted()), this, SLOT(sheetFinished()));
        connect(pinCodeSheet, SIGNAL(rejected()), this, SLOT(sheetFinished()));
        showWindow(pinCodeSheet);
    }
}

void BluetoothPairingProcessHandler::sheetFinished()
{
    bool accepted = false;
    if (pinCodeSheet) {
        accepted = pinCodeSheet->isAccepted();
        trusted = pinCodeSheet->isTrusted();
    } else if (confirmationSheet) {
        accepted = confirmationSheet->isAccepted();
        trusted = confirmationSheet->isTrusted();
    }
    if (accepted) {
        QString pinCode;
        if (pinCodeSheet) {
            pinCode = pinCodeSheet->pinCode();
        }
        switch (requestType) {
        case NoRequest:
            if (pinCodeSheet) {
                pinCodeSheet->setProgressIndicatorVisible(true);
                pinCodeSheet->setReadOnly(true);
            }
            startPairing();
            break;
        case PinCodeRequest:
            agent->providePinCode(device, pinCode);
            break;
        case PasskeyRequest:
            agent->providePasskey(device, pinCode.toUInt());
            break;
        case ConfirmationRequest:
            agent->confirmPasskey(device);
            break;
        default:
            qWarning("Unknown request type %d", requestType);
            break;
        }
        if (confirmationSheet) {
            hideWindow(confirmationSheet);
            confirmationSheet = 0;
        }
    } else {
        if (deviceCreationStarted) {
            adapter->cancelDeviceCreation(device);
        }
        if (requestType != NoRequest) {
            agent->rejectDevice(device);
        }
        cancel();
    }
}

BluetoothPairingProcess::~BluetoothPairingProcess()
{
    if (d_ptr) {
        if (d_ptr->handler) {
            delete d_ptr->handler;
            d_ptr->handler = 0;
        }
        delete d_ptr;
        d_ptr = 0;
    }
}

void BluetoothPairingProcessHandler::cancel()
{
    hideWindows();
    error = "org.bluez.Canceled";
    finished = true;
    emit process->finished();
}

void BluetoothPairingProcessHandler::deviceCreated(const BluetoothDevice &created)
{
    if (created.address() != device.address()) {
        return;
    }
    if (created.isPaired()) {
        // paired without a question from the agent: there was no "trusted" switch to ask
        if (!agent->agentCalled() && !process->isAutoTrusted()) {
            process->setAutoTrusted(true);
        }
        if (process->isAutoTrusted()) {
            trusted = true;
        }
        BluetoothDevice paired(created);
        paired.setTrusted(trusted);
        autoConnect(created);
        hideWindows();
        finished = true;
        emit process->finished();
    }
}

BluetoothPairingProcessHandler::~BluetoothPairingProcessHandler()
{
    hideWindows();
    delete connectionManager;
    delete adapter;
}

void BluetoothPairingProcessHandler::autoConnect(const BluetoothDevice &device)
{
    if (process->isAutoConnected()) {
        delete connectionManager;
        connectionManager = new BluetoothConnectionManager(device, 0);
        if (connectionManager->shouldAutoConnect()) {
            connectionManager->connect();
        }
    }
}

void BluetoothPairingProcessHandler::startSspPairing()
{
    startPairing();
}

void BluetoothPairingProcessHandler::startAutoPairing()
{
    autoPairing = true;
    trusted = true;
    startPairing();
}

void BluetoothPairingProcessHandler::startLegacyPairingWithProvidedPinCode()
{
    trusted = true;
    startPairing();
}

BluetoothPairingProcess::BluetoothPairingProcess(QObject *parent)
    : QObject(parent),
      d_ptr(new BluetoothPairingProcessPrivate)
{
    d_ptr->errorNotification = false;
    d_ptr->dialogServer = 0;
    d_ptr->handler = 0;
    d_ptr->started = false;
    d_ptr->autoTrusted = false;
    d_ptr->autoConnected = true;
    d_ptr->ignoreLegacyPairing = false;
}

void BluetoothPairingProcess::setPinCode(const QString &pinCode)
{
    d_ptr->pinCode = pinCode;
}

QString BluetoothPairingProcess::error() const
{
    if (!d_ptr->handler) {
        return "";
    }
    return d_ptr->handler->error;
}

void BluetoothPairingProcess::setDialogServer(ConnectivityDialogServerInterface *dialogServer)
{
    d_ptr->dialogServer = dialogServer;
}

bool BluetoothPairingProcess::isIgnoreLegacyPairing() const
{
    return d_ptr->ignoreLegacyPairing;
}

void BluetoothPairingProcess::setIgnoreLegacyPairing(bool ignore)
{
    d_ptr->ignoreLegacyPairing = ignore;
}

void BluetoothPairingProcess::setAutoConnected(bool connected)
{
    d_ptr->autoConnected = connected;
}

bool BluetoothPairingProcess::isAutoConnected() const
{
    return d_ptr->autoConnected;
}

void BluetoothPairingProcess::setAutoTrusted(bool trusted)
{
    d_ptr->autoTrusted = trusted;
}

bool BluetoothPairingProcess::isAutoTrusted() const
{
    return d_ptr->autoTrusted;
}

QString BluetoothPairingProcess::pinCode() const
{
    return d_ptr->pinCode;
}

void BluetoothPairingProcess::setErrorNotification(bool notify)
{
    d_ptr->errorNotification = notify;
}

bool BluetoothPairingProcess::isErrorNotification() const
{
    return d_ptr->errorNotification;
}

bool BluetoothPairingProcess::isPairing() const
{
    return d_ptr->handler ? !d_ptr->handler->isFinished() : d_ptr->started;
}

bool BluetoothPairingProcess::isFinished() const
{
    return d_ptr->handler ? d_ptr->handler->isFinished() : false;
}

void BluetoothPairingProcessHandler::hideWindows()
{
    if (pinCodeSheet) {
        hideWindow(pinCodeSheet);
        pinCodeSheet = 0;
    }
    if (confirmationSheet) {
        hideWindow(confirmationSheet);
        confirmationSheet = 0;
    }
}

void BluetoothPairingProcessHandler::hideWindow(MSceneWindow *window)
{
    if (process->d_func()->dialogServer) {
        process->d_func()->dialogServer->hideDialog(window);
    } else {
        window->disappear();
    }
}

void BluetoothPairingProcessHandler::showWindow(MSceneWindow *window)
{
    if (process->d_func()->dialogServer) {
        process->d_func()->dialogServer->showDialog(window);
    } else {
        window->appear();
    }
}

}
