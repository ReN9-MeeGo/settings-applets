#ifndef PSKPROPERTYMAPPER_H
#define PSKPROPERTYMAPPER_H

#include <propertyeditormanager.h>

class MTextEdit;

namespace ConnUi {

class PskPropertyMapperPrivate;

class PskPropertyMapper : public ValueKeyMapperIf
{

public:
    explicit PskPropertyMapper(MTextEdit *);
    virtual ~PskPropertyMapper();
    virtual QString key() const;
    virtual QVariant value() const;
    virtual QStringList invalidKeys() const;

private:
    PskPropertyMapperPrivate *d_ptr;
};

}

#endif
