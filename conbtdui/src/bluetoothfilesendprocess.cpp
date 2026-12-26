#include "bluetoothfilesendprocess.h"
#include "bluetoothfilesendprocess_p.h"
#include "bluetoothdevice.h"
#include "bluetoothobexagent.h"
#include "bluetoothtransfertracker.h"
#include <QDBusConnection>
#include <QDBusConnectionInterface>
#include <QDBusInterface>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QDBusServiceWatcher>
#include <QDebug>
#include <QFileInfo>
#include <QTemporaryFile>
#include <QUrl>
#include <connectivitydialogserverinterface.h>
#include <contactexporter.h>
#include <mimetyperesolver.h>
#include <qtranslator.h>

namespace ConnUi {

void BluetoothFileSendProcessPrivate::callFinished(QDBusPendingCallWatcher *call)
{
    QDBusPendingReply<> reply = *call;
    if (reply.isError()) {
        error(currentTransfer, "SendFiles call failed: " + reply.error().name() + ", " + reply.error().message());
    }
    call->deleteLater();
}

// NONMATCHING: block order (bisim equal)
void BluetoothFileSendProcessPrivate::progress(const QString &transfer, qulonglong transfered, qulonglong total)
{
    if (!(currentTransfer == transfer)) {
        qWarning("Progress for wrong transfer %s received! (expected: %s)",
                 transfer.toUtf8().constData(), currentTransfer.toUtf8().constData());
        return;
    }
    int elapsed = speedTimer.elapsed();
    if (elapsed >= 1000) {
        speed = (transfered - currentBytes) * 1000 / elapsed;
        speedTimer.start();
        currentTotal = total;
        currentBytes = transfered;
        int seconds = 0;
        qulonglong doneBytes = completedBytes + transfered;
        qulonglong allBytes = totalBytes;
        if (speed > 0) {
            int median = tracker->calculateMedianSpeed(speed);
            seconds = (totalBytes - completedBytes - transfered) / median;
            tracker->setFileState(currentFile, BluetoothTransferTracker::Active);
        } else {
            tracker->setFileState(currentFile, BluetoothTransferTracker::Pending);
        }
        tracker->updateStatus(float(doneBytes) / allBytes, seconds, speed);
        emit process->progress();
    }
}

void BluetoothFileSendProcess::addFile(const QString &file)
{
    if (file.startsWith(ContactExporter::ContactIriPrefix)) {
        QTemporaryFile *contactCard = ContactExporter::createContactCardFile(file);
        if (!contactCard) {
            qWarning() << "Contact card file creation failed for" << file;
            return;
        }
        d_ptr->temporaryFiles.append(contactCard);
        d_ptr->files.append(QFileInfo(*contactCard).absoluteFilePath());
        qWarning() << QFileInfo(*contactCard).absoluteFilePath();
    } else if (file.startsWith("file://")) {
        QString localFile;
        QStringList candidates = QStringList() << QUrl::fromEncoded(file.toUtf8()).toLocalFile()
                                               << QUrl(file).toLocalFile()
                                               << QString(file).remove("file://");
        foreach (const QString &candidate, candidates) {
            QFileInfo info(candidate);
            if (info.exists() && info.isFile()) {
                localFile = candidate;
                break;
            }
        }
        if (localFile.isEmpty()) {
            qWarning("BluetoothFileSendProcess: File %s does not exist!", file.toLocal8Bit().constData());
        } else {
            qDebug("BluetoothFileSendProcess: Adding file %s", localFile.toLocal8Bit().constData());
            d_ptr->files.append(localFile);
        }
    } else {
        d_ptr->files.append(file);
    }
}

void BluetoothFileSendProcessPrivate::complete(const QString &transfer)
{
    if (!(currentTransfer == transfer)) {
        qWarning("Complete for wrong transfer %s received! (expected: %s)",
                 transfer.toUtf8().constData(), currentTransfer.toUtf8().constData());
        return;
    }
    completedBytes += currentTotal;
    currentBytes = 0;
    currentTotal = 0;
    ++completedFiles;
    currentTransfer.clear();
    tracker->setFileState(currentFile, BluetoothTransferTracker::Done);
    if (completedFiles == totalFiles) {
        if (dialogServer) {
        if (nfcTransfer) {
            dialogServer->setProperty("SendingNfcProcess", QVariant());
        } else {
            dialogServer->setProperty("SendingBluetoothProcess", QVariant());
        }
        }
        emit process->finished();
    } else {
        removeTemporaryFiles();
        emit process->progress();
    }
}

void BluetoothFileSendProcessPrivate::obexClientServiceUnregistered(const QString &service)
{
    if (service != "org.openobex.client" || currentTransfer.isEmpty()) {
        return;
    }
    error(currentTransfer, "");
}

// NONMATCHING: one alignment word, because progress() before it is a word longer
void BluetoothFileSendProcessPrivate::authorizationRequested(const QString &transfer, const QString &name,
                                                             const QString &, qulonglong length, int)
{
    if (canceled) {
        agent->cancelTransfer(transfer);
        return;
    }
    currentTransfer = transfer;
    currentTotal = length;
    currentBytes = 0;
    currentFile = name;
    speedTimer.start();
    bool found = false;
    foreach (QString file, files) {
        if (name == file) {
            found = true;
        }
    }
    if (found) {
        agent->authorizeTransfer(transfer, QFileInfo(name).fileName());
        emit process->progress();
    } else {
        qWarning("Transfer file not in file list: %s", name.toUtf8().constData());
    }
}

void BluetoothFileSendProcessPrivate::trackerCanceled()
{
    cancel();
    emit process->finished();
}

void BluetoothFileSendProcess::cancel()
{
    if (d_ptr->agent) {
        d_ptr->cancel();
    }
}

void BluetoothFileSendProcessPrivate::cancel()
{
    canceled = true;
    if (dialogServer) {
        if (nfcTransfer) {
            dialogServer->setProperty("SendingNfcProcess", QVariant());
        } else {
            dialogServer->setProperty("SendingBluetoothProcess", QVariant());
        }
    }
    if (!currentTransfer.isEmpty() && agent) {
        agent->cancelTransfer(currentTransfer);
    }
    currentTransfer.clear();
    currentFile.clear();
    removeTemporaryFiles();
}

BluetoothFileSendProcessPrivate::~BluetoothFileSendProcessPrivate()
{
    if (destination) {
        delete destination;
        destination = 0;
    }
    if (agent) {
        delete agent;
        agent = 0;
    }
    if (tracker) {
        delete tracker;
        tracker = 0;
    }
}

QStringList BluetoothFileSendProcess::fileNames() const
{
    return d_ptr->files;
}

void BluetoothFileSendProcessPrivate::removeTemporaryFiles()
{
    foreach (QTemporaryFile *file, temporaryFiles) {
        delete file;
    }
    temporaryFiles.clear();
}

BluetoothFileSendProcessPrivate::BluetoothFileSendProcessPrivate(BluetoothFileSendProcess *process)
    : QObject(process),
      process(process),
      destination(0),
      sendCall(0),
      agent(0),
      canceled(false),
      currentBytes(0),
      currentTotal(0),
      completedBytes(0),
      totalBytes(0),
      speed(0),
      completedFiles(0),
      totalFiles(0),
      tracker(0),
      nfcTransfer(false)
{
}

void BluetoothFileSendProcess::addFiles(const QStringList &files)
{
    foreach (QString file, files) {
        addFile(file);
    }
}

BluetoothFileSendProcess::BluetoothFileSendProcess(ConnectivityDialogServerInterface *dialogServer, QObject *parent)
    : QObject(parent),
      d_ptr(new BluetoothFileSendProcessPrivate(this))
{
    d_ptr->dialogServer = dialogServer;
}

void BluetoothFileSendProcessPrivate::error(const QString &transfer, const QString &error)
{
    if (!(currentTransfer == transfer)) {
        qWarning("Error for wrong transfer %s received! (expected: %s)",
                 transfer.toUtf8().constData(), currentTransfer.toUtf8().constData());
        return;
    }
    if (nfcTransfer) {
        tracker->setError(qtTrId("qtn_nfc_tuidialog_nok_tit"), "");
    } else if (error.contains("forbidden", Qt::CaseInsensitive)) {
        tracker->setError(qtTrId("qtn_conn_bt_t_error"),
                          qtTrId("qtn_conn_bt_t_send_cant") + " "
                          + qtTrId("qtn_conn_bt_t_canceled").arg(destination->name()));
    } else {
        tracker->setError(qtTrId("qtn_conn_bt_t_error"),
                          qtTrId("qtn_conn_bt_t_send_cant") + " "
                          + qtTrId("qtn_conn_bt_t_connection_failed").arg(destination->name()));
    }
    emit process->error(error);
    cancel();
    currentTransfer.clear();
    removeTemporaryFiles();
}

bool BluetoothFileSendProcess::start()
{
    if (!d_ptr->destination) {
        emit error("No destination specified");
        return false;
    }
    if (d_ptr->agent) {
        emit error("Process already started");
        return false;
    }
    return d_ptr->start();
}

BluetoothFileSendProcess::~BluetoothFileSendProcess()
{
}

bool BluetoothFileSendProcessPrivate::start()
{
    QStringList missingFiles;
    canceled = false;
    currentBytes = 0;
    currentTotal = 0;
    completedBytes = 0;
    totalBytes = 0;
    speed = 0;
    completedFiles = 0;
    totalFiles = 0;
    currentFile.clear();
    currentTransfer.clear();
    foreach (QString file, files) {
        QFileInfo info(file);
        if (!info.exists() || !info.isFile()) {
            missingFiles.append(file);
            continue;
        }
        ++totalFiles;
        totalBytes += info.size();
    }
    if (totalFiles <= 0) {
        emit process->error("No files exist");
        return false;
    }
    foreach (QString file, missingFiles) {
        files.removeAll(file);
    }

    delete agent;
    agent = new BluetoothObexAgent(BluetoothObexAgent::Client);
    connect(agent, SIGNAL(authorizationRequested(QString, QString, QString, qulonglong, int)), this,
            SLOT(authorizationRequested(QString, QString, QString, qulonglong, int)));
    connect(agent, SIGNAL(progress(QString, qulonglong, qulonglong)), this,
            SLOT(progress(QString, qulonglong, qulonglong)));
    connect(agent, SIGNAL(complete(QString)), this, SLOT(complete(QString)));
    connect(agent, SIGNAL(error(QString, QString)), this, SLOT(error(QString, QString)));
    if (dialogServer) {
        if (nfcTransfer) {
            dialogServer->setProperty("SendingNfcProcess",
                                      qVariantFromValue(qobject_cast<QObject *>(process)));
        } else {
            dialogServer->setProperty("SendingBluetoothProcess",
                                      qVariantFromValue(qobject_cast<QObject *>(process)));
        }
    }

    QDBusServiceWatcher *watcher =
        new QDBusServiceWatcher("org.openobex.client", QDBusConnection::sessionBus());
    watcher->setParent(this);
    connect(watcher, SIGNAL(serviceUnregistered(QString)), this,
            SLOT(obexClientServiceUnregistered(QString)));
    QDBusConnectionInterface *bus = QDBusConnection::sessionBus().interface();
    if (!bus->isServiceRegistered("org.openobex.client")) {
        if (!bus->startService("org.openobex.client").isValid()) {
            emit process->error("Unable to start openobex client!");
            return false;
        }
    }
    QDBusInterface client("org.openobex.client", "/", "org.openobex.Client");
    if (!client.isValid()) {
        emit process->error("No openobex client found!");
        return false;
    }
    QVariantMap properties;
    properties["Destination"] = destination->address();
    QDBusPendingCall call =
        client.asyncCall("SendFiles", properties, files, qVariantFromValue(QDBusObjectPath(agent->path())));
    sendCall = new QDBusPendingCallWatcher(call, this);
    connect(sendCall, SIGNAL(finished(QDBusPendingCallWatcher*)), this,
            SLOT(callFinished(QDBusPendingCallWatcher*)));

    tracker = new BluetoothTransferTracker(BluetoothTransferTracker::Upload);
    if (nfcTransfer) {
        tracker->setNfcTransfer(true);
    }
    foreach (QString file, files) {
        QString mimeType = MimeTypeResolver::mimeTypeForFilePath(file);
        tracker->addFile(file, mimeType, QString());
    }
    tracker->setSize(totalBytes);
    if (destination) {
        tracker->setTargetName(destination->name());
    }
    tracker->updateStatus(0, 0);
    connect(tracker, SIGNAL(canceled()), this, SLOT(trackerCanceled()));
    return true;
}

BluetoothDevice BluetoothFileSendProcess::destination() const
{
    if (d_ptr->destination) {
        return *d_ptr->destination;
    }
    return BluetoothDevice();
}

void BluetoothFileSendProcess::setDestination(const BluetoothDevice &device)
{
    delete d_ptr->destination;
    d_ptr->destination = new BluetoothDevice(device);
}

int BluetoothFileSendProcess::transferSpeed() const
{
    return d_ptr->speed;
}

qulonglong BluetoothFileSendProcess::transferedBytes() const
{
    return d_ptr->completedBytes + d_ptr->currentBytes;
}

qulonglong BluetoothFileSendProcess::totalBytes() const
{
    return d_ptr->totalBytes;
}

int BluetoothFileSendProcess::transferedFiles() const
{
    return d_ptr->completedFiles;
}

int BluetoothFileSendProcess::totalFiles() const
{
    return d_ptr->totalFiles;
}

QString BluetoothFileSendProcess::currentFile() const
{
    return d_ptr->currentFile;
}

void BluetoothFileSendProcess::setNfcTransfer(bool nfcTransfer)
{
    d_ptr->nfcTransfer = nfcTransfer;
}

}
