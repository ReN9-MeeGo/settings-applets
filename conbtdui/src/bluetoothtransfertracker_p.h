#ifndef BLUETOOTHTRANSFERTRACKER_P_H
#define BLUETOOTHTRANSFERTRACKER_P_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>

namespace ConnUi {

class BluetoothTransferTracker;

class BluetoothTransferTrackerPrivate : public QObject    // sizeof 0x38
{
    Q_OBJECT

public:
    explicit BluetoothTransferTrackerPrivate(BluetoothTransferTracker *);
    virtual ~BluetoothTransferTrackerPrivate();

public slots:
    void transferCanceled();

public:
    void createTuiTransfer();    // ?
    void handleCompletedTransfer(const QString &);    // ?
    void handleActiveFile(const QString &);    // ?
    void updateTransferIcon(const QString &, const QString &);    // ?
    void ensureExistingPath(const QString &);    // ?
    void handlePendingFile();    // ?
    void updateNfcTransferStatus(bool);    // ?
    void isEverythingDone() const;    // ?
    void filesTransferred() const;    // ?

private:
    // members: see notes
};

}

#endif
