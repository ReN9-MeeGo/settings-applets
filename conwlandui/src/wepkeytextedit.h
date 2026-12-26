#ifndef WEPKEYTEXTEDIT_H
#define WEPKEYTEXTEDIT_H

#include "keytextedit.h"

class MWidget;

namespace ConnUi {

class WepKeyTextEdit : public KeyTextEdit
{
    Q_OBJECT

public:
    explicit WepKeyTextEdit(MWidget *parent = 0);
    virtual ~WepKeyTextEdit();

public:
    bool validateKey();
};

}

#endif
