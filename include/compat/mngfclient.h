// PROVISIONAL: libmngfclient.so.0, from its exports, vtable and moc data; sizeof 0xc.
#ifndef MNGFCLIENT_H
#define MNGFCLIENT_H

#include <QObject>
#include <QMap>
#include <QString>
#include <QVariant>

class Q_DECL_IMPORT MNGFClient : public QObject
{
    Q_OBJECT

public:
    explicit MNGFClient(QObject *parent = 0);
    virtual ~MNGFClient();

    // vtable slots 12..16
    virtual quint32 playEvent(const QString &event);
    virtual quint32 playEvent(const QString &event, const QMap<QString, QVariant> &properties);
    virtual void stopEvent(quint32 id);
    virtual void pauseEvent(quint32 id);
    virtual void resumeEvent(quint32 id);

Q_SIGNALS:
    void eventPlayError(quint32 id);
    void eventPlayStopped(quint32 id);
    void eventPlayFinished(quint32 id);

private:
    void *d;
};

#endif
