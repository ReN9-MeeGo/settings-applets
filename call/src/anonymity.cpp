#include "anonymity.h"

#include <TelepathyQt4/AccountFactory>
#include <TelepathyQt4/AccountPropertyFilter>
#include <TelepathyQt4/AccountSet>
#include <TelepathyQt4/ChannelFactory>
#include <TelepathyQt4/ConnectionFactory>
#include <TelepathyQt4/ContactFactory>
#include <TelepathyQt4/PendingReady>
#include <TelepathyQt4/PendingStringList>
#include "debug.h"

const char *ANONYMITYIF = "org.freedesktop.Telepathy.Connection.Interface.Anonymity.AnonymityModes";

Anonymity::Anonymity(QObject *parent) :
    QObject(parent),
    m_mode(NetworkDefault)
{
}

void Anonymity::requestCallerIdSending()
{
    m_accountManager = Tp::AccountManager::create(
        Tp::AccountFactory::create(QDBusConnection::sessionBus(), Tp::Account::FeatureCore));
    connect(m_accountManager->becomeReady(), SIGNAL(finished(Tp::PendingOperation *)),
            this, SLOT(onAMReady(Tp::PendingOperation *)));
}

void Anonymity::onUpdateParametersFinished(Tp::PendingOperation *op)
{
    TRACE << "mode:" << m_mode;
    emit callerIdSendingResult(op->isError() ? Error : m_mode);
}

// NONMATCHING: other registers in the destructor loop of the QStringList; bisim says equal
void Anonymity::setCallerIdSending(Anonymity::AnonymityMode mode)
{
    TRACE << mode;
    m_mode = mode;
    if (!m_account.isNull()) {
        QVariantMap parameters;
        parameters[ANONYMITYIF] = uint(m_mode);
        connect(m_account->updateParameters(parameters, QStringList()),
                SIGNAL(finished(Tp::PendingOperation*)),
                this, SLOT(onUpdateParametersFinished(Tp::PendingOperation*)));
    } else {
        m_mode = NetworkDefault;
    }
}

void Anonymity::onAMReady(Tp::PendingOperation *op)
{
    TRACE;
    if (op->isError() || !m_accountManager->isValid()) {
        emit callerIdSendingResult(Error);
        return;
    }
    Tp::AccountPropertyFilterPtr filter = Tp::AccountPropertyFilter::create();
    filter->addProperty(QLatin1String("cmName"), QLatin1String("ring"));
    filter->addProperty(QLatin1String("protocolName"), QLatin1String("tel"));
    Tp::AccountSetPtr accountSet = m_accountManager->filterAccounts(filter);
    QList<Tp::AccountPtr> accounts = accountSet->accounts();
    if (accounts.isEmpty()) {
        emit callerIdSendingResult(Error);
        return;
    }
    m_account = accounts.first();
    connect(m_account->becomeReady(), SIGNAL(finished(Tp::PendingOperation*)),
            this, SLOT(checkCallerIdSending(Tp::PendingOperation*)));
}

void Anonymity::checkCallerIdSending(Tp::PendingOperation *op)
{
    TRACE << "Tp::PendingOperation::isError:" << op->isError();
    if (m_account.isNull() || op->isError()) {
        emit callerIdSendingResult(Error);
        return;
    }
    QVariantMap parameters = m_account->parameters();
    AnonymityMode mode = NetworkDefault;
    if (parameters.contains(ANONYMITYIF)) {
        bool ok;
        uint flags = parameters[ANONYMITYIF].toUInt(&ok);
        if (ok) {
            TRACE << "flags:" << flags;
            if (flags & HideCallerId)
                mode = HideCallerId;
            else
                mode = AnonymityMode(flags & ShowCallerId);
        }
    }
    emit callerIdSendingResult(mode);
}
