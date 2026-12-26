#ifndef WAPIPRESHAREDKEYTEXTEDIT_H
#define WAPIPRESHAREDKEYTEXTEDIT_H

#include "keytextedit.h"

class MWidget;

namespace ConnUi {

class WapiPresharedKeyTextEditPrivate;

class WapiPresharedKeyTextEdit : public KeyTextEdit
{
    Q_OBJECT

public:
    explicit WapiPresharedKeyTextEdit(MWidget *parent = 0);
    virtual ~WapiPresharedKeyTextEdit();

public slots:
    void setHexMode();
    void setAsciiMode();

public:
    bool isHexMode() const;
    bool validateKey() const;

private:
    WapiPresharedKeyTextEditPrivate *d_ptr;
};

}

#endif
