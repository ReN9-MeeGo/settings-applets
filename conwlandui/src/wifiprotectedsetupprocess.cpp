#include "wifiprotectedsetupprocess.h"
#include "wifiprotectedsetupprocess_p.h"
#include <connectionmodel.h>
#include <connectionprocess.h>
#include <connectionwatcher.h>
#include <internetaccesspoint.h>
#include <internetaccesspointfactory.h>
#include <simplenotification.h>
#include <QDBusConnection>
#include <QDBusInterface>
#include <QFile>
#include <QFinalState>
#include <QState>
#include <QStateMachine>
#include <QTimer>
#include <icd/dbus_api.h>

namespace ConnUi {

static const int WpsTimeout = 120;    // seconds
static const int PinLength = 8;

QString WifiProtectedSetupProcess::pinCode() const
{
    return d_ptr->pinCode;
}

// NONMATCHING: the original tests i < pin.size() again when it reads pin[i]. With i != pin.size() in the loop
// only three branch conditions differ (0.9907).
void WifiProtectedSetupProcess::setMethod(WifiProtectedSetupProcess::Method method)
{
    d_ptr->method = method;
    if (method == PinMethod && d_ptr->pinCode.isEmpty()) {
        QByteArray pin(PinLength, '0');
        QFile random("/dev/urandom");
        if (random.open(QIODevice::ReadOnly)) {
#ifndef NON_MATCHING
            pin = random.read(PinLength);
#else
            pin = random.read(PinLength).leftJustified(PinLength, '0');
#endif
            for (int i = 0; i < pin.size(); ++i) {
                const char &digit = '0' + pin[i] % 10;
                pin[i] = digit;
            }
            random.close();
        }

        // The last digit is the checksum of the WPS specification
        pin[PinLength - 1] = '\0';
        ulong value = QString::fromAscii(pin).toULong();
        value *= 10;
        uint sum = 0;
        sum += 3 * ((value / 10000000) % 10);
        sum += 1 * ((value / 1000000) % 10);
        sum += 3 * ((value / 100000) % 10);
        sum += 1 * ((value / 10000) % 10);
        sum += 3 * ((value / 1000) % 10);
        sum += 1 * ((value / 100) % 10);
        sum += 3 * ((value / 10) % 10);
        pin[PinLength - 1] = '0' + (10 - sum % 10) % 10;
        d_ptr->pinCode = QString::fromAscii(pin);
    }
}

void WifiProtectedSetupProcessPrivate::cleanup()
{
    if (q_ptr->state() != WifiProtectedSetupProcess::Finished) {
        QDBusInterface icd(ICD_DBUS_API_INTERFACE, ICD_DBUS_API_PATH, ICD_DBUS_API_INTERFACE, QDBusConnection::systemBus());
        icd.call(QDBus::NoBlock, ICD_DBUS_API_DISCONNECT_REQ, (uint) ICD_CONNECTION_FLAG_UI_EVENT);
    }
    QDBusConnection::systemBus().disconnect("", "/com/nokia/eap/signal", "com.nokia.eap.signal", "wps_success",
                                            this, SLOT(eapSuccess(QStringList)));
    iapIds.clear();
    errorMessage.clear();
    wpsTimer->stop();
    secondsTimer->stop();
    scanDelayTimer->stop();
}

void WifiProtectedSetupProcessPrivate::scanCompleted()
{
    InternetAccessPointFactory factory;
    InternetAccessPoint iap;
    int row = 0;
    int strength = 0;
    for (; row < connectionModel->rowCount(); ++row) {
        ScanResult result = connectionModel->connectionsAt(row)[0];
        QModelIndex index = connectionModel->index(row, ConnectionModel::SignalStrengthColumn);
        int resultStrength = connectionModel->data(index).toInt();
        if (result.isSaved() && resultStrength > strength) {
            QString id = QString::fromAscii(result.id());
            if (iapIds.contains(id)) {
                strength = resultStrength;
                iap = factory.create(result);
            }
        }
    }
    if (!iap.isValid()) {
        emit error();
        return;
    }
    connectionProcess->addInternetAccessPoint(iap);
    emit connectionSelected();
}

WifiProtectedSetupProcessPrivate::WifiProtectedSetupProcessPrivate(WifiProtectedSetupProcess *q, QString iapId)
    : QObject(q),
      unused(0),
      iapId(iapId),
      q_ptr(q),
      method(WifiProtectedSetupProcess::UnknownMethod),
      connectionModel(new ConnectionModel(this)),
      connectionProcess(new ConnectionProcess(this)),
      state(WifiProtectedSetupProcess::NotStarted)
{
    connectionModel->setFoundConnectionsMode();

    wpsTimer = new QTimer(this);
    wpsTimer->setSingleShot(true);
    wpsTimer->setInterval(WpsTimeout * 1000);
    connect(wpsTimer, SIGNAL(timeout()), this, SLOT(wpsTimeout()));

    secondsTimer = new QTimer(this);
    secondsTimer->setInterval(1000);
    seconds = WpsTimeout;
    connect(secondsTimer, SIGNAL(timeout()), this, SLOT(updateSeconds()));

    scanDelayTimer = new QTimer(this);
    scanDelayTimer->setSingleShot(true);
    scanDelayTimer->setInterval(5000);

    InternetAccessPointFactory factory;
    InternetAccessPoint iap = factory.create(iapId);
    watcher = new ConnectionWatcher(iap, this);

    machine = new QStateMachine(this);
    initialState = new QState;
    waitingState = new QState;
    configuredState = new QState;
    scanDelayState = new QState;
    scanningState = new QState;
    scannedState = new QState;
    connectingState = new QState;
    finishedState = new QFinalState;
    errorState = new QFinalState;

    initialState->addTransition(waitingState);
    waitingState->addTransition(this, SIGNAL(configured()), configuredState);
    waitingState->addTransition(this, SIGNAL(wpsTimeoutSignal()), errorState);
    waitingState->addTransition(this, SIGNAL(error()), errorState);
    waitingState->addTransition(watcher, SIGNAL(disconnected(InternetAccessPoint)), errorState);
    configuredState->addTransition(watcher, SIGNAL(disconnected(InternetAccessPoint)), scanDelayState);
    configuredState->addTransition(wpsTimer, SIGNAL(timeout()), errorState);
    scanDelayState->addTransition(scanDelayTimer, SIGNAL(timeout()), scanningState);
    scanningState->addTransition(connectionModel, SIGNAL(scanStopped()), scannedState);
    scanningState->addTransition(connectionModel, SIGNAL(scanError()), errorState);
    scannedState->addTransition(this, SIGNAL(error()), errorState);
    scannedState->addTransition(this, SIGNAL(connectionSelected()), connectingState);
    connectingState->addTransition(connectionProcess, SIGNAL(finished()), finishedState);
    connectingState->addTransition(connectionProcess, SIGNAL(error(QString)), errorState);

    waitingState->assignProperty(q, "state", WifiProtectedSetupProcess::WaitingSignal);
    configuredState->assignProperty(q, "state", WifiProtectedSetupProcess::Configured);
    scanningState->assignProperty(q, "state", WifiProtectedSetupProcess::Scanning);
    connectingState->assignProperty(q, "state", WifiProtectedSetupProcess::Connecting);

    connect(waitingState, SIGNAL(entered()), this, SLOT(start()));
    connect(waitingState, SIGNAL(entered()), wpsTimer, SLOT(start()));
    connect(waitingState, SIGNAL(entered()), secondsTimer, SLOT(start()));
    connect(configuredState, SIGNAL(exited()), wpsTimer, SLOT(stop()));
    connect(scanDelayState, SIGNAL(entered()), scanDelayTimer, SLOT(start()));
    connect(scanningState, SIGNAL(entered()), connectionModel, SLOT(startScan()));
    connect(scannedState, SIGNAL(entered()), this, SLOT(scanCompleted()));
    connect(connectingState, SIGNAL(entered()), connectionProcess, SLOT(start()));
    connect(finishedState, SIGNAL(entered()), this, SLOT(connectionFinished()));
    connect(errorState, SIGNAL(entered()), this, SLOT(errorHappened()));

    machine->addState(initialState);
    machine->addState(waitingState);
    machine->addState(configuredState);
    machine->addState(scanDelayState);
    machine->addState(scanningState);
    machine->addState(scannedState);
    machine->addState(connectingState);
    machine->addState(finishedState);
    machine->addState(errorState);
    machine->setInitialState(initialState);
}

void WifiProtectedSetupProcessPrivate::start()
{
    switch (method) {
    case WifiProtectedSetupProcess::PinMethod: {
        InternetAccessPointFactory factory;
        InternetAccessPoint iap;
        iap = factory.create(iapId);
        iap.setProperty("EAP_SIMPLE_CONFIG_device_password", pinCode);
        break;
    }
    case WifiProtectedSetupProcess::UnknownMethod:
        errorMessage = "Unknown WPS method";
        emit error();
        return;
    default:
        break;
    }
    if (!QDBusConnection::systemBus().connect("", "/com/nokia/eap/signal", "com.nokia.eap.signal", "wps_success", "as",
                                              this, SLOT(eapSuccess(QStringList)))) {
        qWarning("Unable to connect EAP signal handler!");
        errorMessage = "Signal handler connection failed";
        emit error();
    }
}

WifiProtectedSetupProcessPrivate::~WifiProtectedSetupProcessPrivate()
{
}

void WifiProtectedSetupProcessPrivate::updateSeconds()
{
    --seconds;
    emit q_ptr->secondsRemaining(seconds);
}

void WifiProtectedSetupProcessPrivate::connectionFinished()
{
    q_ptr->setState(WifiProtectedSetupProcess::Finished);
    emit q_ptr->finished();
    cleanup();
}

WifiProtectedSetupProcess::~WifiProtectedSetupProcess()
{
}

void WifiProtectedSetupProcess::setPinCode(const QString &pinCode)
{
    d_ptr->pinCode = pinCode;
}

void WifiProtectedSetupProcessPrivate::eapSuccess(const QStringList &ids)
{
    if (iapIds.isEmpty()) {
        iapIds = ids;
        emit configured();
    }
}

void WifiProtectedSetupProcessPrivate::wpsTimeout()
{
    errorMessage = "WPS timeout";
    SimpleNotification::show("x-nokia.internet", QString(), qtTrId("qtn_conn_error_ic_failed_network"));
    emit wpsTimeoutSignal();
}

void WifiProtectedSetupProcess::start()
{
    if (!d_ptr->machine->isRunning()) {
        d_ptr->machine->start();
    }
}

void WifiProtectedSetupProcess::setState(WifiProtectedSetupProcess::State state)
{
    d_ptr->state = state;
    emit stateChanged(state);
}

WifiProtectedSetupProcess::Method WifiProtectedSetupProcess::method() const
{
    return d_ptr->method;
}

void WifiProtectedSetupProcessPrivate::errorHappened()
{
    q_ptr->setState(WifiProtectedSetupProcess::ErrorOccurred);
    emit q_ptr->error(errorMessage);
    cleanup();
}

void WifiProtectedSetupProcess::abort()
{
    d_ptr->machine->stop();
    d_ptr->cleanup();
}

WifiProtectedSetupProcess::State WifiProtectedSetupProcess::state() const
{
    return d_ptr->state;
}

WifiProtectedSetupProcess::WifiProtectedSetupProcess(QString iapId, QObject *parent)
    : QObject(parent),
      d_ptr(new WifiProtectedSetupProcessPrivate(this, iapId))
{
}

void WifiProtectedSetupProcess::resetTimer()
{
    d_ptr->seconds = WpsTimeout;
    d_ptr->wpsTimer->start(WpsTimeout * 1000);
}

}
