#ifndef NETWORKCONNECTIVITYCONTAINER_H
#define NETWORKCONNECTIVITYCONTAINER_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MContainer>
#include <QString>

class QGraphicsItem;

class NetworkConnectivityContainer : public MContainer    // sizeof 0x3c
{
    Q_OBJECT

public:
    explicit NetworkConnectivityContainer(QGraphicsItem *parent = 0);
    virtual ~NetworkConnectivityContainer();
    virtual void createContent();    // ?

signals:
    void networkConnectivitySwitchButtonClicked(bool checked);

public slots:
    void onLocationSettingsSwitchButtonToggled(bool checked);
    void onLocationSettingsChanged(QString key);

public:
    void buildPortraitLayout();    // ?
    void buildLandscapeLayout();    // ?

private:
    // members: see notes
};

#endif
