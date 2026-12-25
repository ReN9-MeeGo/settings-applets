#ifndef ANONYMITY_H
#define ANONYMITY_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <TelepathyQt4/Account>
#include <TelepathyQt4/AccountManager>
#include <TelepathyQt4/PendingOperation>

class Anonymity : public QObject    // sizeof 0x14
{
    Q_OBJECT

public:
    enum AnonymityMode { AnonymityMode_0 };    // values unknown

public:
    explicit Anonymity(QObject *);
    virtual ~Anonymity() {}

signals:
    void callerIdSendingResult(Anonymity::AnonymityMode result);

private slots:
    void onAMReady(Tp::PendingOperation *);
    void onUpdateParametersFinished(Tp::PendingOperation *op);
    void checkCallerIdSending(Tp::PendingOperation *op);

public:
    void setCallerIdSending(Anonymity::AnonymityMode);
    void requestCallerIdSending();    // ?

private:
    Tp::AccountManagerPtr member_8;    // 0x8
    Tp::AccountPtr member_c;           // 0xc, type is a guess
};

#endif
