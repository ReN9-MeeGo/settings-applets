#ifndef TIMEVIEW_H
#define TIMEVIEW_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MSheet>

class TimeView : public MSheet    // sizeof 0x48
{
    Q_OBJECT

public:
    TimeView();
    virtual ~TimeView();
    virtual void enterDisplayEvent();
    virtual void retranslateUi();
    virtual bool pagePans() const { return false; }

private slots:
    void acceptTime();
    void timeOrDateChangedSlot();
    void pickerTimeChangedSlot(int hour, int min);
    void pickerReleasedSlot();
    void pickerPressedSlot(bool hour, bool minute);
    void finishView();

public:
    void initWidget();    // ?
    void displayTime();    // ?
    void createTimeLabelsLayout();    // ?
    void addHeader();    // ?
    void setDoneButtonEnabled(bool);
    void title() const;    // ?
    void isViewCreated();    // ?

private:
    // members: see notes
};

#endif
