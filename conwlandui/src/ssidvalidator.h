#ifndef SSIDVALIDATOR_H
#define SSIDVALIDATOR_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>
#include <QValidator>

namespace ConnUi {

class SSIDValidator : public QValidator    // sizeof 0xc
{
    Q_OBJECT

public:
    explicit SSIDValidator(QObject *);
    virtual ~SSIDValidator();
    virtual State validate(QString &, int &) const;

private:
    // members: see notes
};

}

#endif
