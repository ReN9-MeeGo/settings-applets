#ifndef NFCHANDOVERREQUESTOR_H
#define NFCHANDOVERREQUESTOR_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QDBusAbstractAdaptor>
#include <QDBusVariant>
#include <QString>

namespace ConnUi {

class NfcHandoverRequestor : public QDBusAbstractAdaptor
{
    Q_OBJECT

public:
    virtual ~NfcHandoverRequestor() {}

public slots:
    void HandoverStarted();
    void HandoverCarrierSelected(QString);
    void HandoverCompleted(QString, QDBusVariant);
    void HandoverFailed(QString);

private:
    // members: see notes
};

}

#endif
