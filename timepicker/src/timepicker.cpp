#include "timepicker.h"

#include <MLibrary>
#include <MWidgetCreator>
#include "timepickermodel.h"

M_LIBRARY
M_REGISTER_WIDGET(TimePicker)

TimePicker::TimePicker(int hours, int minutes, MWidget *parent) :
    MWidgetController(new TimePickerModel(), parent)
{
    setHours(hours);
    setMinutes(minutes);
}

TimePicker::~TimePicker()
{
}

void TimePicker::setMinutes(int minutes)
{
    model()->setMinutes(minutes);
}

void TimePicker::updateData(const QList<const char *> &modifications)
{
    MWidgetController::updateData(modifications);
    foreach (const char *member, modifications) {
        if (member == TimePickerModel::Hours || member == TimePickerModel::Minutes)
            emit timeChanged(hours(), minutes());
    }
}

int TimePicker::minutes()
{
    return model()->minutes();
}

void TimePicker::setHours(int hours)
{
    model()->setHours(hours);
}

int TimePicker::hours()
{
    return model()->hours();
}
