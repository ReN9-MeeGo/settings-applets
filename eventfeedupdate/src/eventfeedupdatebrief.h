#ifndef EVENTFEEDUPDATEBRIEF_H
#define EVENTFEEDUPDATEBRIEF_H

#include <DcpBrief>
#include <MGConfItem>
#include <QList>
#include <QVariant>

//! Combo box with the update interval of the events feed, stored in GConf in minutes.
class EventFeedUpdateBrief : public DcpBrief // sizeof 0x20
{
    Q_OBJECT

public:
    EventFeedUpdateBrief();

    virtual int widgetTypeID() const;
    virtual QString titleText() const;
    virtual void setValue(const QVariant &value);
    virtual QVariant value() const;
    virtual QVariantList possibleValues() const;

private slots:
    void setValueFromGConfItem();

private:
    MGConfItem updateIntervalItem;  // 0x8
    int currentIndex;               // 0x14
    QList<int> intervals;           // 0x18
    QVariantList intervalTexts;     // 0x1c
};

#endif
