#ifndef WPAPSKTEXTEDIT_H
#define WPAPSKTEXTEDIT_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include "keytextedit.h"

class MWidget;

namespace ConnUi {

class WpaPskTextEdit : public KeyTextEdit    // sizeof 0x1c
{
    Q_OBJECT

public:
    explicit WpaPskTextEdit(MWidget *);
    virtual ~WpaPskTextEdit();

public:
    void validateKey() const;    // ?

private:
    // members: see notes
};

}

#endif
