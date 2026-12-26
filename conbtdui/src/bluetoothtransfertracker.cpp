#include "bluetoothtransfertracker.h"
#include "bluetoothtransfertracker_p.h"

#include <contextprovider/ContextProvider>
#include <QDir>
#include <QFileInfo>
#include <QObjectCleanupHandler>
#include <QStringList>
#include <TransferUI/Client>
#include <TransferUI/Transfer>
#include <mimetyperesolver.h>

#define CALL_TRANSFER_UI(call) \
    if (!call) \
        qWarning("BluetoothTransferTracker: Transfer UI call " #call " failed!")

namespace ConnUi {

// The size of these files is not shown.
static QStringList suffixesWithoutSize = QStringList() << "vcard" << "vcf";

int BluetoothTransferTrackerPrivate::instances = 0;
QString BluetoothTransferTrackerPrivate::basePath = "/home/user/MyDocs";
TransferUI::Client *BluetoothTransferTrackerPrivate::client = 0;
ContextProvider::Property *BluetoothTransferTrackerPrivate::nfcTransferStatusProperty = 0;
ContextProvider::Service *BluetoothTransferTrackerPrivate::contextProviderService = 0;
QObjectCleanupHandler *BluetoothTransferTrackerPrivate::cleanupHandler = 0;

void BluetoothTransferTracker::updateStatus(float done, int seconds, int speed)
{
    Q_UNUSED(speed);

    if (!d_ptr->uiShown && !d_ptr->nfcTransfer && done > 0) {
        d_ptr->client->showUI();
        d_ptr->uiShown = true;
    }
    if (!d_ptr->tuiTransfer) {
        d_ptr->createTuiTransfer();
        if (!d_ptr->tuiTransfer) {
            return;
        }
    }
    if (d_ptr->isEverythingDone()) {
        if (d_ptr->nfcTransfer) {
            d_ptr->updateNfcTransferStatus(false);
        }
        return;
    }
    CALL_TRANSFER_UI(d_ptr->tuiTransfer->updateStatus(done, seconds));
}

void BluetoothTransferTrackerPrivate::createTuiTransfer()
{
    if (tuiTransfer || !client) {
        return;
    }

    QFileInfo fileInfo(states.keys().first());
    QString fileName = fileInfo.fileName();
    tuiTransfer = client->registerTransfer(fileName, type == BluetoothTransferTracker::Download ? TransferUI::Client::TRANSFER_TYPES_DOWNLOAD : TransferUI::Client::TRANSFER_TYPES_UPLOAD);
    if (!tuiTransfer) {
        qWarning("Creating Transfer UI transfer failed!");
        return;
    }
    connect(tuiTransfer, SIGNAL(cancel()), this, SLOT(transferCanceled()));

    if (!fileInfo.suffix().isNull() && suffixesWithoutSize.contains(fileInfo.suffix())) {
        CALL_TRANSFER_UI(tuiTransfer->setSize(0));
    } else {
        CALL_TRANSFER_UI(tuiTransfer->setSize(sizeBytes));
    }
    CALL_TRANSFER_UI(tuiTransfer->setEstimate(0));
    CALL_TRANSFER_UI(tuiTransfer->setCanPause(false));
    CALL_TRANSFER_UI(tuiTransfer->setPending(qtTrId("qtn_conn_bt_t_waiting_response").arg(targetName)));
    CALL_TRANSFER_UI(tuiTransfer->setFilesCount(states.size()));
    if (!targetName.isEmpty()) {
        CALL_TRANSFER_UI(tuiTransfer->setTargetName(targetName));
    }
    if (nfcTransfer) {
        CALL_TRANSFER_UI(tuiTransfer->setTransferTypeString( type == BluetoothTransferTracker::Download ? qtTrId("qtn_nfc_tuidialog_dl_tit") : qtTrId("qtn_nfc_tuidialog_up_tit")));
    } else {
        CALL_TRANSFER_UI(tuiTransfer->setTransferTypeString( type == BluetoothTransferTracker::Download ? qtTrId("qtn_conn_bt_t_receive") : qtTrId("qtn_conn_bt_t_send")));
    }

    QString mimeType = mimeTypes[states.keys().first()];
    updateTransferIcon(states.keys().first(), mimeType);
}

void BluetoothTransferTracker::setFileState(const QString &file, BluetoothTransferTracker::State state)
{
    if (!d_ptr->states.contains(file)) {
        return;
    }
    if (d_ptr->states[file] == state) {
        return;
    }
    if (!d_ptr->tuiTransfer) {
        return;
    }
    d_ptr->states[file] = state;
    if (state == Pending) {
        d_ptr->handlePendingFile();
        return;
    }
    if (state == Active) {
        d_ptr->handleActiveFile(file);
    }
    if (d_ptr->isEverythingDone()) {
        d_ptr->handleCompletedTransfer(file);
    } else {
        CALL_TRANSFER_UI(d_ptr->tuiTransfer->setCurrentFileIndex(d_ptr->filesTransferred() + 1));
    }
}

void BluetoothTransferTrackerPrivate::handleCompletedTransfer(const QString &fileName)
{
    if (!uiShown && !nfcTransfer) {
        client->showUI();
        uiShown = true;
    }
    finished = true;
    if (type == BluetoothTransferTracker::Download) {
        updateTransferIcon(uris[fileName], mimeTypes[fileName]);
    }
    CALL_TRANSFER_UI(tuiTransfer->markCompleted(true, QString(), uris[fileName]));
    CALL_TRANSFER_UI(tuiTransfer->markDone());
    if (nfcTransfer) {
        updateNfcTransferStatus(false);
        CALL_TRANSFER_UI(tuiTransfer->setTransferTypeString( type == BluetoothTransferTracker::Download ? qtTrId("qtn_nfc_tuidialog_dlrdy_tit") : qtTrId("qtn_nfc_tuidialog_uprdy_tit")));
    }
}

void BluetoothTransferTracker::addFile(const QString &file, const QString &mimeType, const QString &uri)
{
    if (d_ptr->tuiTransfer) {
        qWarning("Unable to add files while transfer is ongoing!");
        return;
    }
    if (mimeType.isNull()) {
        d_ptr->mimeTypes[file] = "application/octet-stream";
    } else {
        d_ptr->mimeTypes[file] = mimeType;
    }
    d_ptr->states[file] = Pending;
    d_ptr->uris[file] = uri;
}

QString BluetoothTransferTracker::filePath(const QString &file)
{
    if (file.startsWith("/")) {
        return file;
    }
    QString mimeType = d_ptr->mimeTypes[file];
    return filePath(file, mimeType);
}

void BluetoothTransferTrackerPrivate::handleActiveFile(const QString &fileName)
{
    QFileInfo fileInfo(fileName);
    CALL_TRANSFER_UI(tuiTransfer->setName(fileInfo.fileName()));
    QString mimeType = mimeTypes[fileName];
    updateTransferIcon(fileName, mimeType);
    CALL_TRANSFER_UI(tuiTransfer->setActive());
    if (nfcTransfer) {
        updateNfcTransferStatus(true);
    }
}

BluetoothTransferTracker::State BluetoothTransferTracker::transferState(const QString &file) const
{
    return d_ptr->states[file];
}

void BluetoothTransferTrackerPrivate::updateTransferIcon(const QString &fileName, const QString &mimeType)
{
    const QStringList parts = mimeType.toLower().split("/");
    QString mainType = parts.first();
    QString iconId = MimeTypeResolver::iconForFileAndMimeType(fileName, mimeType);
    if (!nfcTransfer && iconId == "icon-m-content-file-unknown-inverse") {
        iconId = "icon-m-content-bluetooth-inverse";
    }
    CALL_TRANSFER_UI(tuiTransfer->setIcon(iconId));
    if ((type == BluetoothTransferTracker::Upload ||
         (type == BluetoothTransferTracker::Download && isEverythingDone())) &&
        (mainType == "image" || mainType == "video")) {
        CALL_TRANSFER_UI(tuiTransfer->setThumbnailForFile(fileName, mimeType));
    }
}

QString BluetoothTransferTracker::filePath(const QString &name, const QString &mimeType)
{
    if (name.startsWith("/")) {
        return name;
    }

    QString path = BluetoothTransferTrackerPrivate::basePath;
    if (mimeType.startsWith("audio")) {
        path += "/Music";
    } else if (mimeType.startsWith("image")) {
        path += "/Pictures";
    } else if (mimeType.startsWith("video")) {
        path += "/Movies";
    }
    path = BluetoothTransferTrackerPrivate::ensureExistingPath(path);
    path.append('/');
    path += name;
    return path;
}

QString BluetoothTransferTrackerPrivate::ensureExistingPath(const QString &path)
{
    QFileInfo info(path);
    if (info.exists()) {
        return path;
    }

    qWarning("Directory %s does not exist!", path.toUtf8().constData());
    QString fallback = basePath;
    info.setFile(fallback);
    if (!info.exists()) {
        qWarning("Directory %s does not exist!", fallback.toUtf8().constData());
        fallback = QDir::homePath();
    }
    return fallback;
}

BluetoothTransferTrackerPrivate::~BluetoothTransferTrackerPrivate()
{
    if (tuiTransfer && client) {
        client->removeTransfer(tuiTransfer->transferId());
    }
    if (tuiTransfer) {
        delete tuiTransfer;
        tuiTransfer = 0;
    }
    --instances;
    if (instances == 0 && client) {
        delete client;
        client = 0;
    }
    if (instances == 0 && cleanupHandler) {
        cleanupHandler->remove(tracker);
        delete cleanupHandler;
        cleanupHandler = 0;
    }
}

void BluetoothTransferTracker::cancelTransfer()
{
    if (d_ptr) {
        d_ptr->transferCanceled();
    }
}

void BluetoothTransferTrackerPrivate::transferCanceled()
{
    if (tuiTransfer) {
        finished = true;
        CALL_TRANSFER_UI(tuiTransfer->markCancelled());
        client->removeTransfer(tuiTransfer->transferId());
        if (nfcTransfer) {
            updateNfcTransferStatus(false);
        }
        emit tracker->canceled();
    }
}

void BluetoothTransferTrackerPrivate::handlePendingFile()
{
    CALL_TRANSFER_UI(tuiTransfer->setPending(qtTrId("qtn_conn_bt_t_waiting_response").arg(targetName)));
}

QStringList BluetoothTransferTracker::files() const
{
    return d_ptr->states.keys();
}

int BluetoothTransferTracker::calculateMedianSpeed(int speed)
{
    if (d_ptr->speeds.size() >= 10) {
        d_ptr->speeds.removeFirst();
    }
    d_ptr->speeds.append(speed);
    if (d_ptr->speeds.size() <= 2) {
        return speed;
    }
    QList<int> sorted = d_ptr->speeds;
    qSort(sorted);
    return sorted[sorted.size() / 2];
}

BluetoothTransferTracker::BluetoothTransferTracker(BluetoothTransferTracker::Type type, QObject *parent)
    : QObject(parent),
      d_ptr(new BluetoothTransferTrackerPrivate(this))
{
    d_ptr->type = type;
}

BluetoothTransferTrackerPrivate::BluetoothTransferTrackerPrivate(BluetoothTransferTracker *tracker)
    : QObject(tracker),
      tracker(tracker),
      finished(false),
      tuiTransfer(0),
      nfcTransfer(false),
      uiShown(false)
{
    ++instances;
    if (!client) {
        client = new TransferUI::Client;
        if (!client) {
            qWarning("BluetoothTransferTrackerPrivate: Unable to initialize TUI client!");
        }
    }
    if (!cleanupHandler) {
        cleanupHandler = new QObjectCleanupHandler;
    }
}

void BluetoothTransferTracker::setError(const QString &title, const QString &errorMsg)
{
    if (d_ptr && !d_ptr->finished) {
        d_ptr->finished = true;
        if (d_ptr->tuiTransfer) {
            CALL_TRANSFER_UI(d_ptr->tuiTransfer->markFailure(title, errorMsg));
            if (d_ptr->nfcTransfer) {
                d_ptr->updateNfcTransferStatus(false);
            }
        }
    }
}

void BluetoothTransferTrackerPrivate::updateNfcTransferStatus(bool active)
{
    if (!nfcTransferStatusProperty) {
        contextProviderService = new ContextProvider::Service(QDBusConnection::SystemBus, "com.nokia.bt_ui.context");
        nfcTransferStatusProperty = new ContextProvider::Property(*contextProviderService, "/com/nokia/bt_ui/nfcTransferStatus");
    }
    if (!active) {
        cleanupHandler->remove(tracker);
    }
    nfcTransferStatusProperty->setValue(!cleanupHandler->isEmpty());
}

bool BluetoothTransferTrackerPrivate::isEverythingDone() const
{
    if (finished) {
        return true;
    }
    foreach (BluetoothTransferTracker::State state, states.values()) {
        if (state != BluetoothTransferTracker::Done) {
            return false;
        }
    }
    return true;
}

int BluetoothTransferTrackerPrivate::filesTransferred() const
{
    int count = 0;
    foreach (BluetoothTransferTracker::State state, states.values()) {
        if (state == BluetoothTransferTracker::Done) {
            ++count;
        }
    }
    return count;
}

BluetoothTransferTracker::~BluetoothTransferTracker()
{
    delete d_ptr;
    d_ptr = 0;
}

void BluetoothTransferTracker::setSize(quint64 bytes)
{
    d_ptr->sizeBytes = bytes;
    if (d_ptr->tuiTransfer) {
        CALL_TRANSFER_UI(d_ptr->tuiTransfer->setSize(bytes));
    }
}

void BluetoothTransferTracker::setTargetName(const QString &targetName)
{
    d_ptr->targetName = targetName;
    if (d_ptr->tuiTransfer) {
        CALL_TRANSFER_UI(d_ptr->tuiTransfer->setTargetName(targetName));
    }
}

void BluetoothTransferTracker::setNfcTransfer(bool nfcTransfer)
{
    d_ptr->nfcTransfer = nfcTransfer;
    if (nfcTransfer) {
        d_ptr->cleanupHandler->add(this);
    }
}

QString BluetoothTransferTracker::targetName() const
{
    return d_ptr->targetName;
}

}
