#ifndef WAPIPSKPROPERTYMAPPER_H
#define WAPIPSKPROPERTYMAPPER_H

#include <propertyeditormanager.h>

namespace ConnUi {

class WapiPresharedKeyTextEdit;

class WapiPskPropertyMapperPrivate;

class WapiPskPropertyMapper : public ValueKeyMapperIf
{

public:
    explicit WapiPskPropertyMapper(WapiPresharedKeyTextEdit *);
    virtual ~WapiPskPropertyMapper();
    virtual QString key() const;
    virtual QVariant value() const;
    virtual QStringList invalidKeys() const;

private:
    WapiPskPropertyMapperPrivate *d_ptr;
};

}

#endif
