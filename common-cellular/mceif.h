#ifndef MCEIF_H
#define MCEIF_H

#include <QObject>
#include <QString>

class QDBusInterface;

// sizeof 0x14 (operator new)
class MceIf : public QObject
{
    Q_OBJECT

public:
    explicit MceIf(QObject *parent = 0);

    bool isOffline();
    bool isCalling();
    void setOnline();

Q_SIGNALS:
    void offlineChanged(bool offline);
    void callingChanged(bool calling);

private Q_SLOTS:
    void doOfflineChanged(unsigned int s);
    void doCallingChanged(const QString &call, const QString &emergency);

private:
    void initIf();
    void checkOffline();
    void checkCalling();
    bool offlineToBool();
    bool callingToBool();

    QDBusInterface *m_mce;  // 0x8
    int m_offline;          // 0xc, -1 until known
    int m_calling;          // 0x10, -1 until known
};

#endif
