#ifndef NFCADAPTER_H
#define NFCADAPTER_H

#include <QObject>
#include <QString>
#include <QVariant>

namespace ConnUi {

class NfcAdapterPrivate;
class NfcAgent;

class NfcAdapter : public QObject    // sizeof 0xc
{
    Q_OBJECT
    Q_PROPERTY(bool powered READ isPowered WRITE setPowered)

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
    bool isPowered() const;
    void unregisterAgent(NfcAgent *);
    void registerAgent(NfcAgent *);
    void setPowered(bool);
    static NfcAdapter *defaultAdapter();
    void setConfirmationEnabled(bool);
    bool isConfirmationEnabled() const;
    bool isValid() const;

private:
    friend class NfcAdapterPrivate;
    NfcAdapterPrivate *d_ptr;    // 0x8
};

}

#endif
