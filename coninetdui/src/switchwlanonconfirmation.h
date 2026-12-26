#ifndef SWITCHWLANONCONFIRMATION_H
#define SWITCHWLANONCONFIRMATION_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MMessageBox>

namespace ConnUi {

class SwitchWlanOnConfirmation : public MMessageBox    // sizeof 0x1c
{
    Q_OBJECT

public:
    SwitchWlanOnConfirmation();
    virtual ~SwitchWlanOnConfirmation();

public:
    void confirmationQuestion() const;    // ?
    void title() const;    // ?

private:
    // members: see notes
};

}

#endif
