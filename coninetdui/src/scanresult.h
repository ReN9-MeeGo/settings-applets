#ifndef SCANRESULT_H
#define SCANRESULT_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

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
    void configuration() const;    // ?
    void setConfiguration(QList<QVariant> const &, const QString &);
    void updateFromScanResult(const ScanResult &);    // ?
    void setFound(bool);
    void setUnknown(bool);
    void expire();    // ?
    bool isSaved() const;
    bool isFound() const;
    bool isAutoConnect() const;
    bool isCellular() const;
    void name() const;    // ?
    void serviceId() const;    // ?
    void serviceType() const;    // ?
    void priority() const;    // ?
    void signalStrength() const;    // ?
    void id() const;    // ?
    void networkType() const;    // ?
    bool isValid() const;

private:
    ScanResultPrivate *d_ptr;
};

}

#endif
