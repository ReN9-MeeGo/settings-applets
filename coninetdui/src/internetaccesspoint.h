#ifndef INTERNETACCESSPOINT_H
#define INTERNETACCESSPOINT_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QHash>
#include <QList>
#include <QMap>
#include <QObject>
#include <QString>
#include <QVariant>

namespace ConnUi {

class ConnectivitySettings;

class InternetAccessPoint : public QObject    // sizeof 0xc/0x20/0x24
{
    Q_OBJECT
    Q_PROPERTY(QString id READ id)
    Q_PROPERTY(QString type READ type)
    Q_PROPERTY(QString name READ name)
    Q_PROPERTY(bool autoConnect READ autoConnect)
    Q_PROPERTY(bool known READ known)
    Q_PROPERTY(int priority READ priority)

public:
    explicit InternetAccessPoint(const InternetAccessPoint &);
    InternetAccessPoint(const QString &, ConnectivitySettings *, QObject *);
    explicit InternetAccessPoint(QList<QVariant> const &);
    InternetAccessPoint();
    virtual ~InternetAccessPoint();

signals:
    void configurationDeleted();

public slots:
    void connect();
    void disconnect();
    void deleteConfiguration();

public:
    void operator<(const InternetAccessPoint &) const;    // ?
    void setProperties(QMap<QString, QVariant> const &);
    void setProperty(const QString &, const QVariant &);
    void setDefaults(QMap<QString, QVariant> const &);
    void operator=(const InternetAccessPoint &);    // ?
    void operator==(const InternetAccessPoint &) const;    // ?
    void setData(QList<QVariant> const &);
    QString type() const;
    QString id() const;
    QString name() const;
    void isAutoConnect() const;    // ?
    void isKnown() const;    // ?
    int priority() const;
    void property(const QString &) const;    // ?
    void properties() const;    // ?
    void setPropertyAliases(QHash<QString, QString> const &);
    void imageName(int) const;    // ?
    void securityImageName() const;    // ?
    void isValid() const;    // ?
    void data() const;    // ?

private:
    // members: see notes
};

}

#endif
