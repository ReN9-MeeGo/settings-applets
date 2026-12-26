#ifndef BLUETOOTHTRANSFERTRACKER_P_H
#define BLUETOOTHTRANSFERTRACKER_P_H

#include <QHash>
#include <QList>
#include <QObject>
#include <QString>
#include "bluetoothtransfertracker.h"

class QObjectCleanupHandler;

namespace ContextProvider {
class Property;
class Service;
}

namespace TransferUI {
class Client;
class Transfer;
}

namespace ConnUi {

class BluetoothTransferTrackerPrivate : public QObject    // sizeof 0x38
{
    Q_OBJECT

public:
    explicit BluetoothTransferTrackerPrivate(BluetoothTransferTracker *tracker);
    virtual ~BluetoothTransferTrackerPrivate();

public slots:
    void transferCanceled();

public:
    void createTuiTransfer();
    void handleCompletedTransfer(const QString &fileName);
    void handleActiveFile(const QString &fileName);
    void updateTransferIcon(const QString &fileName, const QString &mimeType);
    static QString ensureExistingPath(const QString &path);
    void handlePendingFile();
    void updateNfcTransferStatus(bool active);
    bool isEverythingDone() const;
    int filesTransferred() const;

public:
    BluetoothTransferTracker *tracker;                         // 0x8
    BluetoothTransferTracker::Type type;                       // 0xc
    quint64 sizeBytes;                                         // 0x10, not initialised
    bool finished;                                             // 0x18
    QString targetName;                                        // 0x1c
    QHash<QString, QString> mimeTypes;                         // 0x20
    QHash<QString, BluetoothTransferTracker::State> states;    // 0x24
    QHash<QString, QString> uris;                              // 0x28
    TransferUI::Transfer *tuiTransfer;                         // 0x2c
    bool nfcTransfer;                                          // 0x30
    bool uiShown;                                              // 0x31
    QList<int> speeds;                                         // 0x34

    static int instances;
    static QString basePath;
    static TransferUI::Client *client;
    static ContextProvider::Property *nfcTransferStatusProperty;
    static ContextProvider::Service *contextProviderService;
    static QObjectCleanupHandler *cleanupHandler;
};

}

#endif
