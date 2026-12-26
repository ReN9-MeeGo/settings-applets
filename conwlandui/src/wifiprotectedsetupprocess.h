#ifndef WIFIPROTECTEDSETUPPROCESS_H
#define WIFIPROTECTEDSETUPPROCESS_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>

namespace ConnUi {

class WifiProtectedSetupProcess : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString pinCode READ pinCode WRITE setPinCode)
    Q_PROPERTY(Method method READ method WRITE setMethod)
    Q_PROPERTY(State state READ state WRITE setState NOTIFY stateChanged)
    // moc: enum Method { PushButtonMethod = 0, PinMethod = 1, UnknownMethod = 2 }
    // moc: enum State { NotStarted = 0, WaitingSignal = 1, Configured = 2, Scanning = 3, Connecting = 4, Finished = 5, ErrorOccurred = 6 }

public:
    enum Method { Method_0 };    // values unknown
    enum State { State_0 };    // values unknown

public:
    WifiProtectedSetupProcess(QString, QObject *);
    virtual ~WifiProtectedSetupProcess();

signals:
    void stateChanged(State state);
    void secondsRemaining(int seconds);
    void finished();
    void error(const QString &reason);

public slots:
    void start();
    void abort();

public:
    void setMethod(WifiProtectedSetupProcess::Method);
    void setPinCode(const QString &);
    void setState(WifiProtectedSetupProcess::State);
    void resetTimer();    // ?
    State state() const;
    Method method() const;
    QString pinCode() const;

private:
    // members: see notes
};

}

#endif
