#ifndef DATEVIEW_H
#define DATEVIEW_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MLabel>
#include <MSheet>

class DateView : public MSheet    // sizeof 0x38
{
    Q_OBJECT

public:
    DateView();
    virtual ~DateView();
    virtual void enterDisplayEvent();
    virtual void retranslateUi();
    virtual bool pagePans() const { return false; }

private slots:
    void cancelSlot();
    void daySelected(int year, int month, int day);
    void timeOrDateChangedSlot();
    void finishView();
    void acceptDate();

public:
    void initWidget();    // ?
    void addHeader();    // ?
    void displayDate();    // ?
    void setDoneButtonEnabled(bool);
    void title() const;    // ?
    void isViewCreated();    // ?

private:
    // members: see notes
};

class TitleWidget : public MLabel
{

public:
    virtual ~TitleWidget();

private:
    // members: see notes
};

#endif
