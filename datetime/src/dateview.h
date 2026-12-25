#ifndef DATEVIEW_H
#define DATEVIEW_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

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
    virtual void pagePans() const {  }    // body is a guess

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
