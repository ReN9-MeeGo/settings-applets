#ifndef PHONEACTIVATION_H
#define PHONEACTIVATION_H

// Our own declarations for libphoneactivation.so.0, from its .dynsym and moc data; only what the applet uses.
#include <QObject>
#include <QString>

class CherrySmsEngine : public QObject
{
public:
    enum SignupInfo { SignupInfo3 = 3 };    // real name of the value unknown
};

class PhoneActivation : public QObject // sizeof 0x30
{
    Q_OBJECT
public:
    explicit PhoneActivation(QObject *parent = 0);
    bool isSubscribed();
    void setMyNokiaAccepted(bool accepted);
    void subscribe(CherrySmsEngine::SignupInfo info, QString text);
    void unsubscribe();

private:
    char d[0x30 - sizeof(QObject)];
};

class PACustomization : public QObject
{
    Q_OBJECT
public:
    static PACustomization *instance();
    bool isMyNokiaSupported();
};

#endif
