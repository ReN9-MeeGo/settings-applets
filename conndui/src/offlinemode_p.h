#ifndef OFFLINEMODE_P_H
#define OFFLINEMODE_P_H

#include <QList>
#include <QObject>
#include "radiostate.h"

class MMessageBox;

namespace ConnUi {

class OfflineMode;

class OfflineModePrivate : public QObject
{
    Q_OBJECT

public:
    OfflineModePrivate();
    virtual ~OfflineModePrivate();

    RadioState radio;    // 0x8
    QList<OfflineMode *> clients;    // 0x14
    MMessageBox *dialog;    // 0x18

public slots:
    void radioEnabledChanged(bool enabled);
    void queryDialogFinished(int status);
};

}

#endif
