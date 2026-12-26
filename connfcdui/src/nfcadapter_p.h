#ifndef NFCADAPTER_P_H
#define NFCADAPTER_P_H

#include <QDBusAbstractAdaptor>
#include <QObject>
#include <QList>
#include <QString>
#include <QTime>
#include <QVariant>

class QDBusInterface;
class QDBusPendingCallWatcher;
class QDBusServiceWatcher;
class QDBusVariant;

namespace ConnUi {

class NfcAdapter;
class RadioState;

class NfcAdapterPrivate : public QObject    // sizeof 0x20
{
    Q_OBJECT

public:
    NfcAdapterPrivate();
    virtual ~NfcAdapterPrivate();

public slots:
    void propertyChanged(const QString &property, const QDBusVariant &value);
    void serviceRegistered();
    void serviceUnregistered();
    void handoverCallFinished(QDBusPendingCallWatcher *watcher);
    void handoverStarted();
    void handoverCarrierSelected(const QString &carrier);
    void handoverCompleted(const QString &carrier, const QDBusVariant &data);
    void handoverFailed(const QString &reason);

public:
    void getProperties();
    void setProperty(const QString &, const QVariant &);
    void startNfcService();
    bool isNfcServiceStarted();
    bool isValid() const;

    static NfcAdapterPrivate *instance;
    static QList<NfcAdapter *> adapters;
    static bool adapterBroken;

    QTime startTime;                        // 0x8
    bool propertiesValid;                   // 0xc
    QVariantMap properties;                 // 0x10
    QDBusInterface *interface;              // 0x14
    QDBusServiceWatcher *serviceWatcher;    // 0x18
    RadioState *radioState;                 // 0x1c
};

// The object path that the NFC daemon calls. NfcAdapterPrivate gets the calls as signals.
class NfcHandoverRequestor : public QDBusAbstractAdaptor
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "com.nokia.nfc.HandoverRequestor")

public:
    explicit NfcHandoverRequestor(NfcAdapterPrivate *adapter) : QDBusAbstractAdaptor(adapter), adapter(adapter) {}
    virtual ~NfcHandoverRequestor() {}

public slots:
    void HandoverStarted() {}
    void HandoverCarrierSelected(const QString &) {}
    void HandoverCompleted(const QString &, const QDBusVariant &) {}
    void HandoverFailed(const QString &) {}

private:
    NfcAdapterPrivate *adapter;    // 0x8
};

}

#endif
