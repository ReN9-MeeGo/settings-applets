#ifndef WAPIPSKPROPERTYMAPPER_H
#define WAPIPSKPROPERTYMAPPER_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include "valuekeymapperif.h"

namespace ConnUi {

class WapiPresharedKeyTextEdit;

class WapiPskPropertyMapper : public ValueKeyMapperIf    // sizeof 0x8
{

public:
    explicit WapiPskPropertyMapper(WapiPresharedKeyTextEdit *);
    virtual ~WapiPskPropertyMapper();
    virtual void key() const;    // ?
    virtual void value() const;    // ?
    virtual void invalidKeys() const;    // ?

private:
    // members: see notes
};

}

#endif
