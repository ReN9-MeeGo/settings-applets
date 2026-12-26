#ifndef RADIOSTATE_P_H
#define RADIOSTATE_P_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>

class QDBusPendingCallWatcher;

namespace ConnUi {

class RadioStatePrivate : public QObject
{
    Q_OBJECT

public:
    virtual ~RadioStatePrivate();

public slots:
    void stateSignal(quint32 radioBits);
    void statusCallback(QDBusPendingCallWatcher *watcher);
    void setEnabledCallback(QDBusPendingCallWatcher *watcher);

private:
    // members: see notes
};

}

#endif
