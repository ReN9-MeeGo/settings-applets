#ifndef MAINVIEW_H
#define MAINVIEW_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <DcpStylableWidget>
#include <QString>
#include "viewid.h"

class DrillListItem;
class QGraphicsWidget;

class MainView : public DcpStylableWidget    // sizeof 0x54
{
    Q_OBJECT

public:
    explicit MainView(QGraphicsWidget *);
    virtual ~MainView();
    virtual void retranslateUi();
    virtual bool back();
    virtual QString title() const;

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

public:
    void initWidget();    // ?
    void setupItem(DrillListItem *, QString, QString);
    void isViewCreated();    // ?

private:
    // members: see notes
};

#endif
