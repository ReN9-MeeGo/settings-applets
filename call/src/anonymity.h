#ifndef ANONYMITY_H
#define ANONYMITY_H

#include <QObject>
#include <TelepathyQt4/Account>
#include <TelepathyQt4/AccountManager>
#include <TelepathyQt4/PendingOperation>

// caller id setting of the ring account
class Anonymity : public QObject    // sizeof 0x14
{
    Q_OBJECT

public:
    // Error is -1, the other values are those of Telepathy's AnonymityModeFlags; the names are guesses
    enum AnonymityMode {
        Error = -1,
        NetworkDefault = 0,
        HideCallerId = 1,
        ShowCallerId = 2
    };

    explicit Anonymity(QObject *parent = 0);
    virtual ~Anonymity() {}

    void setCallerIdSending(Anonymity::AnonymityMode mode);
    void requestCallerIdSending();

signals:
    void callerIdSendingResult(Anonymity::AnonymityMode result);

private slots:
    void onAMReady(Tp::PendingOperation *op);
    void onUpdateParametersFinished(Tp::PendingOperation *op);
    void checkCallerIdSending(Tp::PendingOperation *op);

private:
    Tp::AccountManagerPtr m_accountManager;    // 0x8
    Tp::AccountPtr m_account;                  // 0xc
    AnonymityMode m_mode;                      // 0x10
};

#endif
