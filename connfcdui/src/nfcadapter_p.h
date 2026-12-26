#ifndef NFCADAPTER_P_H
#define NFCADAPTER_P_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QDBusAbstractAdaptor>
#include <QObject>
#include <QString>
#include <QVariant>

class QDBusPendingCallWatcher;
class QDBusVariant;

namespace ConnUi {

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
    void getProperties();    // ?
    void setProperty(const QString &, const QVariant &);
    void startNfcService();    // ?
    void isNfcServiceStarted();    // ?
    bool isValid() const;

private:
    // members: see notes
};

class NfcHandoverRequestor : public QDBusAbstractAdaptor
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "com.nokia.nfc.HandoverRequestor")

public:
    virtual ~NfcHandoverRequestor() {}

public slots:
    void HandoverStarted() {}
    void HandoverCarrierSelected(const QString &) {}
    void HandoverCompleted(const QString &, const QDBusVariant &) {}
    void HandoverFailed(const QString &) {}

private:
    // members: see notes
};

}

#endif
