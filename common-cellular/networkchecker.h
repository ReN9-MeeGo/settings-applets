#ifndef NETWORKCHECKER_H
#define NETWORKCHECKER_H

#include <CellularQt/NetworkCell>
#include <QObject>

using namespace Cellular;

class NetworkChecker : public QObject    // sizeof 0x10
{
    Q_OBJECT

public:
    explicit NetworkChecker(QObject *parent = 0);
    virtual ~NetworkChecker();

    void clean();
    bool isNetworkOn();

signals:
    void networkStatus(bool networkOn);

private slots:
    void servicesChanged(NetworkCell::Services flags);

private:
    void init();

    NetworkCell *m_cell;    // 0x8
    bool m_networkOn;       // 0xc
};

#endif
