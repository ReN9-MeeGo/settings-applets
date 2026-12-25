#ifndef SIMCONTAINER_H
#define SIMCONTAINER_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <MWidgetController>
#include <QString>

class MWidget;

class SimContainer : public MWidgetController    // sizeof 0x34
{
    Q_OBJECT

public:
    explicit SimContainer(MWidget *);
    virtual ~SimContainer();
    virtual void retranslateUi();

signals:
    void activationRequested();
    void unlockRequested();
    void pinRequestToggled(bool);
    void changePinRequested();

public:
    void showErrorItem(const QString &);    // ?
    void showActivateSimItem(bool);    // ?
    void showUnlockSimItem(bool);    // ?
    void showPinRequestItem(bool);    // ?
    void setPinRequestState(bool);
    void pinSwitchState();    // ?
    void removeItem(MWidget *);    // ?
    void itemIndex(MWidget *);    // ?

private:
    // members: see notes
};

#endif
