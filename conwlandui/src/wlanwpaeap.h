#ifndef WLANWPAEAP_H
#define WLANWPAEAP_H

#include <QMap>
#include <QString>
#include <QStringList>
#include <QVariant>

namespace ConnUi {

class WlanWpaEapPrivate;

/// EAP types and methods from GConf, by the name of their directory.
class WlanWpaEap
{
public:
    WlanWpaEap();
    virtual ~WlanWpaEap();

    static const QString TypeTls;
    static const QString TypeTtls;
    static const QString TypePeap;
    static const QString MethodEapGtc;
    static const QString MethodEapMsChapV2;
    static const QString MethodMsChapV2;

    bool isAutoConnectable(const QMap<QString, QVariant> &properties);
    QStringList typeNames(QStringList types) const;
    QString typeName(QString type) const;
    QVariantList typeValues(QStringList types) const;
    void cleanProperties(QMap<QString, QVariant> &properties);
    QString valueToType(int value) const;
    QVariant typeValue(QString type) const;
    QString valueToMethod(int value) const;
    QStringList methods(QString type) const;
    QStringList methodNames(QStringList methods) const;
    QString methodName(QString method) const;
    QVariantList methodValues(QStringList methods) const;
    QVariant methodValue(QString method) const;
    QStringList types() const;

private:
    WlanWpaEapPrivate *d_ptr;    // 0x4
};

}

#endif
