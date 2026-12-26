#ifndef BLUETOOTHTRANSFERTRACKER_H
#define BLUETOOTHTRANSFERTRACKER_H

#include <QObject>
#include <QString>
#include <QStringList>

namespace ConnUi {

class BluetoothTransferTrackerPrivate;

class BluetoothTransferTracker : public QObject    // sizeof 0xc
{
    Q_OBJECT
    Q_PROPERTY(QStringList files READ files)
    Q_PROPERTY(QString targetName READ targetName WRITE setTargetName)
    Q_ENUMS(Type)
    Q_ENUMS(State)

public:
    enum Type { Download = 0, Upload = 1 };
    enum State { Pending = 0, Active = 1, Done = 2 };

public:
    BluetoothTransferTracker(BluetoothTransferTracker::Type type, QObject *parent = 0);
    virtual ~BluetoothTransferTracker();

signals:
    void canceled();

public slots:
    void updateStatus(float done, int seconds, int speed = int());
    void setSize(quint64 bytes);
    void setError(const QString &title, const QString &errorMsg);
    void cancelTransfer();

public:
    void setFileState(const QString &file, BluetoothTransferTracker::State state);
    void addFile(const QString &file, const QString &mimeType, const QString &name);
    static QString filePath(const QString &file);
    State transferState(const QString &file) const;
    static QString filePath(const QString &name, const QString &mimeType);
    QStringList files() const;
    int calculateMedianSpeed(int speed);
    void setTargetName(const QString &name);
    void setNfcTransfer(bool nfcTransfer);
    QString targetName() const;

private:
    Q_DECLARE_PRIVATE(BluetoothTransferTracker)
    BluetoothTransferTrackerPrivate *d_ptr;    // 0x8
};

}

#endif
