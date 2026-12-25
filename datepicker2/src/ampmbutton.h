#ifndef AMPMBUTTON_H
#define AMPMBUTTON_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <MButton>

class AMPMButtonPrivate
{

public:
    virtual ~AMPMButtonPrivate();

private:
    // members: see notes
};

class AMPMButton : public MButton
{
    Q_OBJECT

public:
    virtual ~AMPMButton();

signals:
    void stateChanged();

public slots:
    void toggleAMPM();

private:
    // members: see notes
};

#endif
