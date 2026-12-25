#ifndef AUTOSYNCBUTTON_H
#define AUTOSYNCBUTTON_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <MStylableWidget>

class MOrientationChangeEvent;
class MWidget;

class AutoSyncButton : public MStylableWidget    // sizeof 0x2c
{
    Q_OBJECT

public:
    explicit AutoSyncButton(MWidget *);
    virtual ~AutoSyncButton();
    virtual void orientationChangeEvent(MOrientationChangeEvent *);
    virtual void retranslateUi();

signals:
    void toggled(bool checked);

private slots:
    void toggledSlot(bool checked);
    void datetimeSettingsChangedSlot();
    void finishWidget();

public:
    void initWidget();    // ?
    void setLayoutMaxWidth(M::Orientation);

private:
    // members: see notes
};

#endif
