#ifndef SSIDTEXTEDIT_H
#define SSIDTEXTEDIT_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include "keytextedit.h"

class MWidget;

namespace ConnUi {

class SSIDTextEdit : public KeyTextEdit    // sizeof 0x1c
{
    Q_OBJECT

public:
    explicit SSIDTextEdit(MWidget *);
    virtual ~SSIDTextEdit();

public:
    void validateKey() const;    // ?

private:
    // members: see notes
};

}

#endif
