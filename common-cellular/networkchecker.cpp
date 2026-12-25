#include "networkchecker.h"

#include "debug.h"

void NetworkChecker::clean()
{
    TRACE;
    m_networkOn = false;
}

NetworkChecker::NetworkChecker(QObject *parent) :
    QObject(parent),
    m_cell(0),
    m_networkOn(false)
{
    TRACE;
    init();
}

NetworkChecker::~NetworkChecker()
{
    TRACE;
    clean();
}

void NetworkChecker::servicesChanged(NetworkCell::Services flags)
{
    TRACE << flags << "old state:" << m_networkOn;
    bool networkOn = flags & NetworkCell::CSService;
    if (m_networkOn != networkOn) {
        m_networkOn = networkOn;
        emit networkStatus(m_networkOn);
    }
}

void NetworkChecker::init()
{
    m_cell = new NetworkCell(this);
    m_networkOn = m_cell->services() & NetworkCell::CSService;
    connect(m_cell, SIGNAL(servicesChanged(NetworkCell::Services)),
            this, SLOT(servicesChanged(NetworkCell::Services)));
}

bool NetworkChecker::isNetworkOn()
{
    return m_networkOn;
}
