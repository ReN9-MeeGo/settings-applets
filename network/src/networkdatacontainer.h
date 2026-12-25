#ifndef NETWORKDATACONTAINER_H
#define NETWORKDATACONTAINER_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MContainer>
#include "datacountersettings.h"
#include <QVariant>

class MWidget;

class NetworkDataContainer : public MContainer    // sizeof 0x34
{
    Q_OBJECT

public:
    explicit NetworkDataContainer(MWidget *);
    virtual ~NetworkDataContainer();
    virtual void retranslateUi();

signals:
    void countersButtonReleased();

private slots:
    void changeRoamingState(int);
    void changeBGNormalState(bool state);
    void changeBGRoamingState(bool state);
    void gconfValueChanged(int, QVariant);

public:
    void createContent();    // ?
    void BGNormalStateChanged(bool);    // ?
    void BGRoamingStateChanged(bool);    // ?
    void defaultStateIndex();    // ?
    void updateBGRoamingSwitch();    // ?

private:
    // members: see notes
};

#endif
