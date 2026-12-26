#ifndef WEPKEYVALIDATOR_H
#define WEPKEYVALIDATOR_H

#include <QObject>
#include <QString>
#include <QValidator>

namespace ConnUi {

class WepKeyValidatorPrivate;

class WepKeyValidator : public QValidator
{
    Q_OBJECT

public:
    explicit WepKeyValidator(QObject *);
    virtual ~WepKeyValidator();
    virtual State validate(QString &, int &) const;

private:
    WepKeyValidatorPrivate *d_ptr;
};

}

#endif
