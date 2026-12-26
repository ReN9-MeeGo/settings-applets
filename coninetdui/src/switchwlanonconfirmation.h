#ifndef SWITCHWLANONCONFIRMATION_H
#define SWITCHWLANONCONFIRMATION_H

#include <MMessageBox>

namespace ConnUi {

class SwitchWlanOnConfirmation : public MMessageBox    // sizeof 0x1c
{
    Q_OBJECT

public:
    SwitchWlanOnConfirmation();
    virtual ~SwitchWlanOnConfirmation();

public:
    QString confirmationQuestion() const;
    QString title() const;
};

}

#endif
