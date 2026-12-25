#include "eventfeedupdatebrief.h"
#include <DcpWidgetTypes>

EventFeedUpdateBrief::EventFeedUpdateBrief() :
    updateIntervalItem("/desktop/meego/event_feed/update_interval"),
    currentIndex(0)
{
    intervals << 0 << 10 << 30 << 60 << 180 << 720 << 1440;

    intervalTexts << qtTrId("qtn_home_events_settings_autoupdates_value_off")
                  << qtTrId("qtn_home_events_settings_autoupdates_value_minutes").arg(intervals[1])
                  << qtTrId("qtn_home_events_settings_autoupdates_value_minutes").arg(intervals[2])
                  << qtTrId("qtn_home_events_settings_autoupdates_value_hours", intervals[3] / 60)
                  << qtTrId("qtn_home_events_settings_autoupdates_value_hours", intervals[4] / 60)
                  << qtTrId("qtn_home_events_settings_autoupdates_value_hours", intervals[5] / 60)
                  << qtTrId("qtn_home_events_settings_autoupdates_value_hours", intervals[6] / 60);

    setValueFromGConfItem();
    connect(&updateIntervalItem, SIGNAL(valueChanged()), this, SLOT(setValueFromGConfItem()));
}

QVariantList EventFeedUpdateBrief::possibleValues() const
{
    return intervalTexts;
}

void EventFeedUpdateBrief::setValue(const QVariant &value)
{
    currentIndex = value.toInt();
    updateIntervalItem.set(intervals[currentIndex]);
    emit valuesChanged();
}

void EventFeedUpdateBrief::setValueFromGConfItem()
{
    int interval = updateIntervalItem.value().toInt();
    int index = 0;
    while (index < intervals.count() - 1 && intervals[index] < interval) {
        index++;
    }

    if (interval != intervals[index]) {
        updateIntervalItem.set(intervals[index]);
    }

    if (index != currentIndex) {
        currentIndex = index;
        emit valuesChanged();
    }
}

QString EventFeedUpdateBrief::titleText() const
{
    return qtTrId("qtn_home_events_settings_autoupdates_title");
}

QVariant EventFeedUpdateBrief::value() const
{
    return currentIndex;
}

int EventFeedUpdateBrief::widgetTypeID() const
{
    return DcpWidgetType::ComboBox;
}
