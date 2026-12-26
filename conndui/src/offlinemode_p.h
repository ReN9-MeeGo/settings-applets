#ifndef OFFLINEMODE_P_H
#define OFFLINEMODE_P_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>

namespace ConnUi {

class OfflineModePrivate : public QObject
{
    Q_OBJECT

public:
    virtual ~OfflineModePrivate();

public slots:
    void radioEnabledChanged(bool enabled);
    void queryDialogFinished(int status);

private:
    // members: see notes
};

}

#endif
