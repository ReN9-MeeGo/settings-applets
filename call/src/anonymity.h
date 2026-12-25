#ifndef ANONYMITY_H
#define ANONYMITY_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <QObject>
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
    // members: see notes
};

#endif
