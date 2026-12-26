#ifndef WAPIPSKVALIDATOR_H
#define WAPIPSKVALIDATOR_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>
#include <QValidator>

namespace ConnUi {

class WapiPresharedKeyTextEdit;

class WapiPskValidator : public QValidator    // sizeof 0xc
{
    Q_OBJECT

public:
    WapiPskValidator(WapiPresharedKeyTextEdit *, QObject *);
    virtual ~WapiPskValidator();
    virtual State validate(QString &, int &) const;

private:
    // members: see notes
};

}

#endif
