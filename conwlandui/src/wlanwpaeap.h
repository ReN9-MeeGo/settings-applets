#ifndef WLANWPAEAP_H
#define WLANWPAEAP_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QMap>
#include <QString>
#include <QStringList>
#include <QVariant>

namespace ConnUi {

class WlanWpaEap
{

public:
    WlanWpaEap();
    virtual ~WlanWpaEap();

public:
    void isAutoConnectable(QMap<QString, QVariant> const &);    // ?
    void typeNames(QStringList) const;    // ?
    void typeName(QString) const;    // ?
    void typeValues(QStringList) const;    // ?
    void cleanProperties(QMap<QString, QVariant> &);    // ?
    void valueToType(int) const;    // ?
    void typeValue(QString) const;    // ?
    void valueToMethod(int) const;    // ?
    void methods(QString) const;    // ?
    void methodNames(QStringList) const;    // ?
    void methodName(QString) const;    // ?
    void methodValues(QStringList) const;    // ?
    void methodValue(QString) const;    // ?
    void types() const;    // ?

private:
    // members: see notes
};

class WlanWpaEapPrivate
{

public:
    void readTypes();    // ?

private:
    // members: see notes
};

}

#endif
