#ifndef INTERNETACCESSPOINT_H
#define INTERNETACCESSPOINT_H

#include <QHash>
#include <QList>
#include <QMap>
#include <QObject>
#include <QString>
#include <QVariant>

namespace ConnUi {

class ConnectivitySettings;

class InternetAccessPointPrivate;

class InternetAccessPoint : public QObject    // sizeof 0xc/0x20/0x24
{
    Q_OBJECT
    Q_PROPERTY(QString id READ id)
    Q_PROPERTY(QString type READ type)
    Q_PROPERTY(QString name READ name)
    Q_PROPERTY(bool autoConnect READ isAutoConnect)
    Q_PROPERTY(bool known READ isKnown)
    Q_PROPERTY(int priority READ priority)

public:
    InternetAccessPoint(const InternetAccessPoint &);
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
    bool operator<(const InternetAccessPoint &) const;
    void setProperties(QMap<QString, QVariant> const &);
    void setProperty(const QString &, const QVariant &);
    void setDefaults(QMap<QString, QVariant> const &);
    InternetAccessPoint &operator=(const InternetAccessPoint &);
    bool operator==(const InternetAccessPoint &) const;
    void setData(QList<QVariant> const &);
    QString type() const;
    QString id() const;
    QString name() const;
    bool isAutoConnect() const;
    bool isKnown() const;
    int priority() const;
    QVariant property(const QString &) const;
    QMap<QString, QVariant> properties() const;
    void setPropertyAliases(QHash<QString, QString> const &);
    QString imageName(int) const;
    QString securityImageName() const;
    bool isValid() const;
    const QList<QVariant> &data() const;

private:
    InternetAccessPointPrivate *d_ptr;    // 0x8
};

}

#endif
