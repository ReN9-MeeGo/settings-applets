#ifndef SCANRESULT_P_H
#define SCANRESULT_P_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QList>
#include <QString>
#include <QVariant>

class QByteArray;

namespace ConnUi {

class ScanResultPrivate    // sizeof 0x38
{

public:
    ScanResultPrivate();
    virtual ~ScanResultPrivate();

public:
    void operator==(const ScanResultPrivate &) const;    // ?
    void networkIdMatches(const QByteArray &) const;    // ?
    void setConfiguration(QList<QVariant> const &, const QString &);
    void updateFromSignalArguments(QList<QVariant> const &);    // ?
    void updateFromScanResult(const ScanResultPrivate &);    // ?
    void updateAutoConnectFromSettings();    // ?
    void operator<(const ScanResultPrivate &) const;    // ?
    void isCellular() const;    // ?
    void configuration() const;    // ?
    void name() const;    // ?
    void isAutoConnect() const;    // ?
    void isFound() const;    // ?
    void isSaved() const;    // ?
    void expire();    // ?
    void setUnknown(bool);
    void setFound(bool);

private:
    // members: see notes
};

}

#endif
