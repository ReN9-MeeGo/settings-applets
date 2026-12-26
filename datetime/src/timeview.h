#ifndef TIMEVIEW_H
#define TIMEVIEW_H

#include <MSheet>

class MLabel;
class MLayout;
class MLinearLayoutPolicy;
class MLocale;
class TimePicker;

//! The page that sets the time.
class TimeView : public MSheet    // sizeof 0x48
{
    Q_OBJECT

public:
    TimeView();
    virtual ~TimeView();

    virtual void enterDisplayEvent();
    virtual bool pagePans() const { return false; }
    QString title() const;

private slots:
    void acceptTime();
    void timeOrDateChangedSlot();
    void pickerTimeChangedSlot(int hour, int min);
    void pickerReleasedSlot();
    void pickerPressedSlot(bool hour, bool minute);
    void finishView();

private:
    virtual void retranslateUi();
    void initWidget();
    void displayTime();
    void createTimeLabelsLayout();
    void addHeader();
    void setDoneButtonEnabled(bool enabled);
    bool isViewCreated();

    TimePicker *picker;                     // 0x1c
    MLabel *hourLabel;                      // 0x20
    MLabel *separatorLabel;                 // 0x24
    MLabel *minuteLabel;                    // 0x28
    MLabel *ampmLabel;                      // 0x2c
    MLayout *labelsLayout;                  // 0x30
    MLinearLayoutPolicy *ampmFirstPolicy;   // 0x34
    MLinearLayoutPolicy *ampmLastPolicy;    // 0x38
    MLinearLayoutPolicy *noAmpmPolicy;      // 0x3c
    MLocale *locale;                        // 0x40
    bool updating;                          // 0x44
    bool viewCreated;                       // 0x45
    bool timeChanged;                       // 0x46
};

#endif
