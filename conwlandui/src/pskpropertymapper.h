#ifndef PSKPROPERTYMAPPER_H
#define PSKPROPERTYMAPPER_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include "valuekeymapperif.h"

class MTextEdit;

namespace ConnUi {

class PskPropertyMapper : public ValueKeyMapperIf    // sizeof 0x8
{

public:
    explicit PskPropertyMapper(MTextEdit *);
    virtual ~PskPropertyMapper();
    virtual void key() const;    // ?
    virtual void value() const;    // ?
    virtual void invalidKeys() const;    // ?

private:
    // members: see notes
};

}

#endif
