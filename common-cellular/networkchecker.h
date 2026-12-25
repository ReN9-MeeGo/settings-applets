#ifndef NETWORKCHECKER_H
#define NETWORKCHECKER_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <CellularQt/NetworkCell>
#include <QObject>

using namespace Cellular;

class NetworkChecker : public QObject    // sizeof 0x10
{
    Q_OBJECT

public:
    explicit NetworkChecker(QObject *);
    virtual ~NetworkChecker();

signals:
    void networkStatus(bool networkOn);

private slots:
    void servicesChanged(NetworkCell::Services flags);

public:
    void clean();    // ?
    void init();    // ?
    void isNetworkOn();    // ?

private:
    // members: see notes
};

#endif
