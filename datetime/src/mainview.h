#ifndef MAINVIEW_H
#define MAINVIEW_H

#include "viewid.h"
#include <DcpStylableWidget>
#include <QPointer>

class AutoSyncButton;
class DateView;
class DrillListItem;
class MComboBox;
class MLocale;

//! The main page of the applet.
class MainView : public DcpStylableWidget    // sizeof 0x54
{
    Q_OBJECT

public:
    explicit MainView(QGraphicsWidget *parent = 0);
    virtual ~MainView();

    virtual QString title() const;
    virtual bool back();

signals:
    void refererToChangeWidget(View::Id);

private slots:
    void showTimeZoneView();
    void updateTimeText();
    void updateDateText();
    void updateTimeZoneText();
    void updateTimeFormatText();
    void updateClockTypeText();
    void updateAutoUpdateSwitch();
    void showDateView();
    void showTimeView();
    void datetimeChangedSlot();
    void datetimeSettingsChangedSlot();
    void timeFormatCBoxActivatedSlot(int idx);
    void clockTypeCBoxActivatedSlot(int idx);
    void mlocaleSettingsChanged();
    void finishMainView();

private:
    virtual void retranslateUi();
    void initWidget();
    void setupItem(DrillListItem *item, QString title, QString subtitle);
    bool isViewCreated();

    void *unused1[3];                   // 0x20
    DrillListItem *dateButton;          // 0x2c
    DrillListItem *timeButton;          // 0x30
    void *unused2;                      // 0x34
    MComboBox *timeFormatCBox;          // 0x38
    MComboBox *clockTypeCBox;           // 0x3c
    DrillListItem *timeZoneButton;      // 0x40
    AutoSyncButton *autoSyncButton;     // 0x44
    MLocale *locale;                    // 0x48
    bool viewCreated;                   // 0x4c
    QPointer<DateView> dateView;        // 0x50
};

#endif
