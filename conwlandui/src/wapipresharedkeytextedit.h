#ifndef WAPIPRESHAREDKEYTEXTEDIT_H
#define WAPIPRESHAREDKEYTEXTEDIT_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include "keytextedit.h"

class MWidget;

namespace ConnUi {

class WapiPresharedKeyTextEdit : public KeyTextEdit    // sizeof 0x20
{
    Q_OBJECT

public:
    explicit WapiPresharedKeyTextEdit(MWidget *);
    virtual ~WapiPresharedKeyTextEdit();

public slots:
    void setHexMode();
    void setAsciiMode();

public:
    void isHexMode() const;    // ?
    void validateKey() const;    // ?

private:
    // members: see notes
};

}

#endif
