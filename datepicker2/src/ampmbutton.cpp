#include "ampmbutton.h"

#include <MLocale>
#include <MWidgetCreator>

M_REGISTER_WIDGET(AMPMButton)

class AMPMButtonPrivate
{
public:
    AMPMButtonPrivate(AMPMButton *q);
    virtual ~AMPMButtonPrivate();
    void init();

private:
    AMPMButton *q_ptr;    // 0x4
};

void AMPMButton::toggleAMPM()
{
    setAm(!isAm());
}

void AMPMButton::setAm(bool am)
{
    if (model()->am() != am) {
        model()->setAm(am);
        if (isAm()) {
            setText(qtTrId("qtn_comm_time_am"));
            setStyleName(model()->amStyle());
        } else {
            setText(qtTrId("qtn_comm_time_pm"));
            setStyleName(model()->pmStyle());
        }
        updateGeometry();
        emit stateChanged();
    }
}

AMPMButton::AMPMButton(QGraphicsItem *parent) :
    MButton(parent, new AMPMButtonModel),
    d_ptr(new AMPMButtonPrivate(this))
{
    setText(qtTrId("qtn_comm_time_am"));
    setAmStyle("Am");
    setPmStyle("Pm");
}

AMPMButton::~AMPMButton()
{
    delete d_ptr;
    d_ptr = 0;
}

void AMPMButton::setAmStyle(const QString &style)
{
    model()->setAmStyle(style);
    if (isAm()) {
        setStyleName(model()->amStyle());
        updateGeometry();
    }
}

void AMPMButton::setPmStyle(const QString &style)
{
    model()->setPmStyle(style);
    if (!isAm()) {
        setStyleName(model()->pmStyle());
        updateGeometry();
    }
}

bool AMPMButton::isAm()
{
    return model()->am();
}

void AMPMButton::setToggleEnabled(bool enabled)
{
    model()->setToggleEnabled(enabled);
    if (enabled)
        connect(this, SIGNAL(released()), this, SLOT(toggleAMPM()), Qt::UniqueConnection);
    else
        disconnect(this, SIGNAL(released()), this, SLOT(toggleAMPM()));
}

AMPMButtonPrivate::AMPMButtonPrivate(AMPMButton *q) :
    q_ptr(q)
{
}

AMPMButtonPrivate::~AMPMButtonPrivate()
{
}

void AMPMButtonPrivate::init()
{
}
