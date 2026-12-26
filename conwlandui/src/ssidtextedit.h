#ifndef SSIDTEXTEDIT_H
#define SSIDTEXTEDIT_H

#include "keytextedit.h"

class MWidget;

namespace ConnUi {

class SSIDTextEdit : public KeyTextEdit
{
    Q_OBJECT

public:
    explicit SSIDTextEdit(MWidget *parent = 0);
    virtual ~SSIDTextEdit();

public:
    bool validateKey() const;
};

}

#endif
