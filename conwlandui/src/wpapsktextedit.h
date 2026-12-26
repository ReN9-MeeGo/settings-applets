#ifndef WPAPSKTEXTEDIT_H
#define WPAPSKTEXTEDIT_H

#include "keytextedit.h"

class MWidget;

namespace ConnUi {

class WpaPskTextEdit : public KeyTextEdit
{
    Q_OBJECT

public:
    explicit WpaPskTextEdit(MWidget *parent = 0);
    virtual ~WpaPskTextEdit();

public:
    bool validateKey() const;
};

}

#endif
