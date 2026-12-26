#ifndef WPAPSKVALIDATOR_H
#define WPAPSKVALIDATOR_H

#include <QObject>
#include <QString>
#include <QValidator>

namespace ConnUi {

class WpaPskValidatorPrivate;

class WpaPskValidator : public QValidator
{
    Q_OBJECT

public:
    explicit WpaPskValidator(QObject *);
    virtual ~WpaPskValidator();
    virtual State validate(QString &, int &) const;

private:
    WpaPskValidatorPrivate *d_ptr;
};

}

#endif
