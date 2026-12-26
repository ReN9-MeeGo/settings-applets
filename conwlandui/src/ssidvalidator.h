#ifndef SSIDVALIDATOR_H
#define SSIDVALIDATOR_H

#include <QObject>
#include <QString>
#include <QValidator>

namespace ConnUi {

class SSIDValidatorPrivate;

class SSIDValidator : public QValidator
{
    Q_OBJECT

public:
    explicit SSIDValidator(QObject *);
    virtual ~SSIDValidator();
    virtual State validate(QString &, int &) const;

private:
    SSIDValidatorPrivate *d_ptr;
};

}

#endif
