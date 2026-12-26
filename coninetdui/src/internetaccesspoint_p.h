#ifndef INTERNETACCESSPOINT_P_H
#define INTERNETACCESSPOINT_P_H

#include <QHash>
#include <QList>
#include <QMap>
#include <QString>
#include <QVariant>

namespace ConnUi {

class ConnectivitySettings;

class InternetAccessPointPrivate    // sizeof 0x20
{

public:
    explicit InternetAccessPointPrivate(const InternetAccessPointPrivate &);
    explicit InternetAccessPointPrivate(QList<QVariant> const &);
    InternetAccessPointPrivate(const QString &, ConnectivitySettings *);
    virtual ~InternetAccessPointPrivate();

public:
    bool isAutoConnect() const;
    bool isKnown() const;
    QString name() const;
    QString type() const;
    int priority() const;
    QVariant property(const QString &) const;
    bool operator==(const InternetAccessPointPrivate &) const;
    void disconnect();
    void connect();
    QMap<QString, QVariant> properties() const;
    QString id() const;
    void setProperty(const QString &, const QVariant &);
    bool deleteConfiguration();

    bool valid;    // 0x4
    QList<QVariant> data;    // 0x8
    QMap<QString, QVariant> defaults;    // 0xc
    QHash<QString, QString> aliases;    // 0x10
    QString iapId;    // 0x14
    ConnectivitySettings *settings;    // 0x18
    bool ownSettings;    // 0x1c
};

}

#endif
