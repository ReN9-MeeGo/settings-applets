#ifndef AMPMBUTTON_H
#define AMPMBUTTON_H

#include <MButton>
#include "ampmbuttonmodel.h"

class AMPMButtonPrivate;

class AMPMButton : public MButton    // sizeof 0x20
{
    Q_OBJECT
    M_CONTROLLER(AMPMButton)

public:
    explicit AMPMButton(QGraphicsItem *parent = 0);
    virtual ~AMPMButton();

    bool isAm();
    void setAm(bool am);
    void setAmStyle(const QString &style);
    void setPmStyle(const QString &style);
    void setToggleEnabled(bool enabled);

signals:
    void stateChanged();

public slots:
    void toggleAMPM();

private:
    Q_DECLARE_PRIVATE(AMPMButton)

    AMPMButtonPrivate *d_ptr;    // 0x1c
};

#endif
