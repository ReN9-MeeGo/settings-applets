#include "mynokiabusinesslogic.h"
#include "log.h"
#include <phoneactivation.h>
#include <qmdevicemode.h>

void MyNokiaBusinessLogic::setSubscribed(bool subscribe)
{
    DEBUG("subscribe = %s", LOG_BOOL(subscribe));
    if (subscribe == isSubscribed()) {
        DEBUG("nothing changed");
        return;
    }

    if (subscribe) {
        phoneActivation->setMyNokiaAccepted(true);
        phoneActivation->subscribe(CherrySmsEngine::SignupInfo3, "");
    } else {
        phoneActivation->unsubscribe();
    }
    emit changed();
}

void MyNokiaBusinessLogic::networkModeChanged(QString mnc)
{
    DEBUG("new network mode: %s", LOG_STR(mnc));
    emit networkModeChanged(simAvailable());
}

void MyNokiaBusinessLogic::offlineStateChanged()
{
    emit networkModeChanged(simAvailable());
}

bool MyNokiaBusinessLogic::simAvailable()
{
    QString mcc = networkInfo->homeMobileCountryCode();
    bool sim = true;
    if (mcc.isEmpty() || !mcc.toInt()) {
        DEBUG("Sim not available");
        sim = false;
    } else {
        DEBUG("Sim available");
    }
    if (sim && deviceMode->getMode() != MeeGo::QmDeviceMode::Normal) {
        DEBUG("Device is in offline mode");
        return false;
    }
    DEBUG("Device online");
    return sim;
}

MyNokiaBusinessLogic::MyNokiaBusinessLogic() :
    phoneActivation(new PhoneActivation),
    networkInfo(new QtMobility::QSystemNetworkInfo),
    deviceMode(0)
{
    connect(phoneActivation, SIGNAL(finished (bool, QString)), this, SLOT(smsSent (bool,QString)), Qt::QueuedConnection);
    connect(networkInfo, SIGNAL(currentMobileNetworkCodeChanged (QString)), this, SLOT(networkModeChanged (QString)));
    connect(networkInfo, SIGNAL(currentMobileNetworkCodeChanged (QString)), PACustomization::instance(), SLOT(simChanged ()));

    deviceMode = new MeeGo::QmDeviceMode;
    connect(deviceMode, SIGNAL(deviceModeChanged (MeeGo::QmDeviceMode::DeviceMode)), this, SLOT(offlineStateChanged ()));
}

MyNokiaBusinessLogic::~MyNokiaBusinessLogic()
{
    delete deviceMode;
    deviceMode = 0;
    delete networkInfo;
    networkInfo = 0;
    delete phoneActivation;
    phoneActivation = 0;
}

bool MyNokiaBusinessLogic::isSubscribed()
{
    return isSupported() && phoneActivation->isSubscribed();
}

void MyNokiaBusinessLogic::smsSent(bool success, QString)
{
    DEBUG("");
    emit smsSentFinished(success);
}

bool MyNokiaBusinessLogic::isSupported()
{
    return PACustomization::instance()->isMyNokiaSupported();
}
