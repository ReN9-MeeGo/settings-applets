#ifndef WAPIPSKVALIDATOR_H
#define WAPIPSKVALIDATOR_H

#include <QObject>
#include <QString>
#include <QValidator>

namespace ConnUi {

class WapiPresharedKeyTextEdit;

class WapiPskValidatorPrivate;

class WapiPskValidator : public QValidator
{
    Q_OBJECT

public:
    WapiPskValidator(WapiPresharedKeyTextEdit *, QObject *);
    virtual ~WapiPskValidator();
    virtual State validate(QString &, int &) const;

private:
    WapiPskValidatorPrivate *d_ptr;
};

}

#endif
