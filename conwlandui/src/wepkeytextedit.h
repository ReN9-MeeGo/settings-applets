#ifndef WEPKEYTEXTEDIT_H
#define WEPKEYTEXTEDIT_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include "keytextedit.h"

class MWidget;

namespace ConnUi {

class WepKeyTextEdit : public KeyTextEdit    // sizeof 0x1c
{
    Q_OBJECT

public:
    explicit WepKeyTextEdit(MWidget *);
    virtual ~WepKeyTextEdit();

public:
    void validateKey();    // ?

private:
    // members: see notes
};

}

#endif
