#ifndef AMPMBUTTONMODEL_H
#define AMPMBUTTONMODEL_H


#include <mbuttonmodel.h>
#include <QString>

class AMPMButtonModel : public MButtonModel
{
    Q_OBJECT
    M_MODEL(AMPMButtonModel)

    M_MODEL_PROPERTY(bool, am, Am, true, true)
    M_MODEL_PROPERTY(QString, amStyle, AmStyle, true, QString())
    M_MODEL_PROPERTY(QString, pmStyle, PmStyle, true, QString())
    M_MODEL_PROPERTY(bool, toggleEnabled, ToggleEnabled, true, false)
};

#endif
