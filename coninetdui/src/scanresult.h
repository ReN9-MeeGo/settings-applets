#ifndef SCANRESULT_H
#define SCANRESULT_H

#include <QByteArray>
#include <QDebug>
#include <QHash>
#include <QList>
#include <QString>
#include <QVariant>

namespace ConnUi {

class InternetAccessPoint;

class ScanResultPrivate;

class ScanResult    // sizeof 0x8
{

public:
    ScanResult(const ScanResult &);
    ScanResult();
    explicit ScanResult(const InternetAccessPoint &);
    explicit ScanResult(QList<QVariant> const &);
    virtual ~ScanResult();

public:
    ScanResult &operator=(const ScanResult &);
    bool operator==(const ScanResult &) const;
    bool operator<(const ScanResult &) const;
    QList<QVariant> configuration() const;
    void setConfiguration(QList<QVariant> const &, const QString &);
    void updateFromScanResult(const ScanResult &);
    void setFound(bool);
    void setUnknown(bool);
    void expire();
    bool isSaved() const;
    bool isFound() const;
    bool isAutoConnect() const;
    bool isCellular() const;
    QString name() const;
    QString serviceId() const;
    QString serviceType() const;
    int priority() const;
    int signalStrength() const;
    QByteArray id() const;
    QString networkType() const;
    bool isValid() const;

private:
    ScanResultPrivate *d_ptr;    // 0x4
};

inline uint qHash(const ScanResult &result)
{
    QList<QVariant> data = result.configuration();
    return qHash(data[0].toString()) ^ ::qHash(data[1].toUInt()) ^ qHash(data[2].toString())
        ^ qHash(data[3].toString()) ^ qHash(data[5].toString());
}

}

QDebug operator<<(QDebug dbg, const ConnUi::ScanResult &result);

#endif
