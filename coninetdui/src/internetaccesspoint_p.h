#ifndef INTERNETACCESSPOINT_P_H
#define INTERNETACCESSPOINT_P_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QList>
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
    void isAutoConnect() const;    // ?
    void isKnown() const;    // ?
    void name() const;    // ?
    void type() const;    // ?
    void priority() const;    // ?
    void property(const QString &) const;    // ?
    void operator==(const InternetAccessPointPrivate &) const;    // ?
    void disconnect();    // ?
    void connect();    // ?
    void properties() const;    // ?
    void id() const;    // ?
    void setProperty(const QString &, const QVariant &);
    void deleteConfiguration();    // ?

private:
    // members: see notes
};

}

#endif
