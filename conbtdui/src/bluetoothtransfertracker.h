#ifndef BLUETOOTHTRANSFERTRACKER_H
#define BLUETOOTHTRANSFERTRACKER_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>
#include <QStringList>

namespace ConnUi {

class BluetoothTransferTracker : public QObject    // sizeof 0xc
{
    Q_OBJECT
    Q_PROPERTY(QStringList files READ files)
    Q_PROPERTY(QString targetName READ targetName WRITE setTargetName)
    // moc: enum Type { Download = 0, Upload = 1 }
    // moc: enum State { Pending = 0, Active = 1, Done = 2 }

public:
    enum State { State_0 };    // values unknown
    enum Type { Type_0 };    // values unknown

public:
    BluetoothTransferTracker(BluetoothTransferTracker::Type, QObject *);
    virtual ~BluetoothTransferTracker();

signals:
    void canceled();

public slots:
    void updateStatus(float done, int seconds, int speed = int());
    void setSize(quint64 bytes);
    void setError(const QString &title, const QString &errorMsg);
    void cancelTransfer();

public:
    void setFileState(const QString &, BluetoothTransferTracker::State);
    void addFile(const QString &, const QString &, const QString &);    // ?
    void filePath(const QString &);    // ?
    void transferState(const QString &) const;    // ?
    void filePath(const QString &, const QString &);    // ?
    QStringList files() const;
    void calculateMedianSpeed(int);    // ?
    void setTargetName(const QString &);
    void setNfcTransfer(bool);
    QString targetName() const;

private:
    // members: see notes
};

}

#endif
