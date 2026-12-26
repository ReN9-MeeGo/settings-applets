#ifndef RADIOSTATE_P_H
#define RADIOSTATE_P_H

#include <QMap>
#include <QObject>
#include "radiostate.h"

class QDBusInterface;
class QDBusPendingCallWatcher;

namespace ConnUi {

class RadioStatePrivate : public QObject
{
    Q_OBJECT

public:
    RadioStatePrivate();
    virtual ~RadioStatePrivate();

    static RadioState::Radios fromMce(quint32 bits);
    static quint32 toMce(RadioState::Radios radios);
    bool enabled(RadioState *client) const;
    QDBusInterface *mce();
    void requestStatus();

    quint32 states;    // 0x8
    QDBusPendingCallWatcher *statusWatcher;    // 0xc
    QMap<RadioState *, quint32> clients;    // 0x10
    QDBusInterface *interface;    // 0x14

public slots:
    void stateSignal(quint32 radioBits);
    void statusCallback(QDBusPendingCallWatcher *watcher);
    void setEnabledCallback(QDBusPendingCallWatcher *watcher);
};

}

#endif
