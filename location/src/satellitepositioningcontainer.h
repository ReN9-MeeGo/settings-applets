#ifndef SATELLITEPOSITIONINGCONTAINER_H
#define SATELLITEPOSITIONINGCONTAINER_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MContainer>
#include <QString>

class QGraphicsItem;

class SatellitePositioningContainer : public MContainer    // sizeof 0x6c
{
    Q_OBJECT

public:
    explicit SatellitePositioningContainer(QGraphicsItem *parent = 0);
    virtual ~SatellitePositioningContainer();
    virtual void createContent();    // ?

signals:
    void gpsDeviceButtonClicked();
    void satellitePositioningSwitchButtonClicked(bool checked);

public slots:
    void onLocationSettingsButtonCurrentIndexChanged(int index);
    void onLocationSettingsButtonActivated(int index);
    void onLocationSettingsButtonClicked();
    void onLocationSettingsSwitchButtonToggled(bool checked);
    void onLocationSettingsChanged(QString key);
    void onPairNewDeviceButtonClicked();
    void onPairNewDeviceDone(QString address, QString name);

public:
    void buildLandscapeLayout();    // ?
    void init();    // ?
    void buildPortraitLayout();    // ?

private:
    // members: see notes
};

#endif
