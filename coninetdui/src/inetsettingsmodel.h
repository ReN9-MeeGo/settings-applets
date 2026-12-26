#ifndef INETSETTINGSMODEL_H
#define INETSETTINGSMODEL_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>

namespace ConnUi {

class InetSettingsModel : public QObject    // sizeof 0xc
{
    Q_OBJECT
    Q_PROPERTY(TxPower wlanTxPower READ wlanTxPower WRITE setWlanTxPower)
    Q_PROPERTY(bool internetEnabled READ internetEnabled WRITE setInternetEnabled NOTIFY internetEnabledChanged)
    Q_PROPERTY(bool keepMeConnected READ keepMeConnected WRITE setKeepMeConnected NOTIFY keepMeConnectedChanged)
    Q_PROPERTY(bool allowBackgroundConnections READ allowBackgroundConnections WRITE setAllowBackgroundConnections NOTIFY allowBackgroundConnectionsChanged)
    Q_PROPERTY(bool allowBackgroundConnectionsRoaming READ allowBackgroundConnectionsRoaming WRITE setAllowBackgroundConnectionsRoaming NOTIFY allowBackgroundConnectionsRoamingChanged)
    // moc: enum TxPower { TxPower100mw = 0, TxPower10mw = 1 }

public:
    enum TxPower { TxPower_0 };    // values unknown

public:
    explicit InetSettingsModel(QObject *);
    virtual ~InetSettingsModel();

signals:
    void internetEnabledChanged(bool);
    void keepMeConnectedChanged(bool);
    void allowBackgroundConnectionsChanged(bool);
    void allowBackgroundConnectionsRoamingChanged(bool);

public slots:
    void setWlanTxPower(TxPower txPower);
    void setWlanTxPower(int txPower);
    void setInternetEnabled(bool enabled);
    void setKeepMeConnected(bool enabled);
    void setAllowBackgroundConnections(bool enabled);
    void setAllowBackgroundConnectionsRoaming(bool enabled);

public:
    bool allowBackgroundConnectionsRoaming() const;
    void setWlanTxPower(InetSettingsModel::TxPower);
    void setWlanTxPower(int);
    bool keepMeConnected() const;
    TxPower wlanTxPower() const;
    bool allowBackgroundConnections() const;
    bool internetEnabled() const;

private:
    // members: see notes
};

}

#endif
