#ifndef SCANRESULT_P_H
#define SCANRESULT_P_H

#include <QByteArray>
#include <QList>
#include <QString>
#include <QVariant>

namespace ConnUi {

class ScanResultPrivate    // sizeof 0x38
{

public:
    ScanResultPrivate();
    virtual ~ScanResultPrivate();

public:
    bool operator==(const ScanResultPrivate &) const;
    bool networkIdMatches(const QByteArray &) const;
    void setConfiguration(QList<QVariant> const &, const QString &);
    void updateFromSignalArguments(QList<QVariant> const &);
    void updateFromScanResult(const ScanResultPrivate &);
    void updateAutoConnectFromSettings();
    bool operator<(const ScanResultPrivate &) const;
    bool isCellular() const;
    QList<QVariant> configuration() const;
    QString name() const;
    bool isAutoConnect() const;
    bool isFound() const;
    bool isSaved() const;
    void expire();
    void setUnknown(bool);
    void setFound(bool);

    static const QString NETWORK_TYPE_HIDDEN;

    QString networkType;    // 0x4
    QByteArray networkId;    // 0x8
    QString serviceType;    // 0xc
    QString serviceId;    // 0x10
    int signalStrength;    // 0x14
    int priority;    // 0x18
    uint serviceAttributes;    // 0x1c
    uint networkAttributes;    // 0x20
    QString serviceName;    // 0x24
    QString networkName;    // 0x28
    int servicePriority;    // 0x2c
    int networkPriority;    // 0x30
    bool found;    // 0x34
    bool unknown;    // 0x35
};

}

#endif
