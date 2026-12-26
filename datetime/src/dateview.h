#ifndef DATEVIEW_H
#define DATEVIEW_H

#include <MSheet>

class DatePicker;
class MLabel;
class MLocale;

//! The page that sets the date.
class DateView : public MSheet    // sizeof 0x38
{
    Q_OBJECT

public:
    DateView();
    virtual ~DateView();

    virtual void enterDisplayEvent();
    virtual bool pagePans() const { return false; }
    QString title() const;

private slots:
    void cancelSlot();
    void daySelected(int year, int month, int day);
    void timeOrDateChangedSlot();
    void finishView();
    void acceptDate();

private:
    virtual void retranslateUi();
    void initWidget();
    void addHeader();
    void displayDate();
    void setDoneButtonEnabled(bool enabled);
    bool isViewCreated();

    int year;               // 0x1c
    int month;              // 0x20
    int day;                // 0x24
    DatePicker *picker;     // 0x28
    MLocale *locale;        // 0x2c
    MLabel *dateLabel;      // 0x30
    bool viewCreated;       // 0x34
};

#endif
