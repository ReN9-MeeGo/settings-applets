#ifndef TIMEPICKERMODEL_H
#define TIMEPICKERMODEL_H


#include <MWidgetModel>

class TimePickerModel : public MWidgetModel
{
    Q_OBJECT
    M_MODEL(TimePickerModel)

    M_MODEL_PROPERTY(int, hours, Hours, true, 7)
    M_MODEL_PROPERTY(int, minutes, Minutes, true, 0)
};

#endif
