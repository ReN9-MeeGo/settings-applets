#ifndef AUTOSYNCBUTTON_H
#define AUTOSYNCBUTTON_H

#include <MStylableWidget>

class MButton;
class MLabel;
class QGraphicsLinearLayout;

//! Switch for the automatic update of the time.
class AutoSyncButton : public MStylableWidget    // sizeof 0x2c
{
    Q_OBJECT

public:
    explicit AutoSyncButton(MWidget *parent = 0);
    virtual ~AutoSyncButton();

signals:
    void toggled(bool checked);

protected:
    virtual void orientationChangeEvent(MOrientationChangeEvent *event);
    virtual void retranslateUi();

private slots:
    void toggledSlot(bool checked);
    void datetimeSettingsChangedSlot();
    void finishWidget();

private:
    void initWidget();
    void setLayoutMaxWidth(M::Orientation orientation);

    MLabel *label;                      // 0x1c
    MButton *button;                    // 0x20
    QGraphicsLinearLayout *layout;      // 0x24
    int updating;                       // 0x28
};

#endif
