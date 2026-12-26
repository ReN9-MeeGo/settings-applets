#ifndef NFCADAPTER_H
#define NFCADAPTER_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>
#include <QVariant>

namespace ConnUi {

class NfcAgent;

class NfcAdapter : public QObject    // sizeof 0xc
{
    Q_OBJECT
    Q_PROPERTY(bool powered READ powered WRITE setPowered)

public:
    explicit NfcAdapter(QObject *);
    virtual ~NfcAdapter();

signals:
    void propertyChanged(const QString &property);
    void adapterInvalid();
    void adapterValid();
    void handoverStarted();
    void handoverCarrierSelected(const QString &carrier);
    void handoverCompleted(const QString &carrier, const QVariant &data);
    void handoverFailed(const QString &reason);

public slots:
    void requestHandover(const QString &carrier, const QString &type);
    void cancelHandoverRequest(const QString &carrier);

public:
    void isPowered() const;    // ?
    void unregisterAgent(NfcAgent *);    // ?
    void registerAgent(NfcAgent *);    // ?
    void setPowered(bool);
    void defaultAdapter();    // ?
    void setConfirmationEnabled(bool);
    void isConfirmationEnabled() const;    // ?
    void isValid() const;    // ?

private:
    // members: see notes
};

}

#endif
