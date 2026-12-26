#ifndef SATELLITEPOSITIONINGCONTAINER_H
#define SATELLITEPOSITIONINGCONTAINER_H

#include <MContainer>
#include <QDBusConnection>
#include <QDBusMessage>
#include <QList>
#include <QString>
#include <QStringList>

class MButton;
class MComboBox;
class MLabel;
class MLayout;
class MLinearLayoutPolicy;
class MStylableWidget;
class QGraphicsItem;
class SettingsInterface;

class SatellitePositioningContainer : public MContainer    // sizeof 0x6c
{
    Q_OBJECT

public:
    explicit SatellitePositioningContainer(QGraphicsItem *parent = 0);
    virtual ~SatellitePositioningContainer();

    virtual void createContent();
    void buildLandscapeLayout();
    void init();
    void buildPortraitLayout();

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

private:
    QList<MComboBox *> m_comboBoxes;               // 0x1c
    QList<MButton *> m_switchButtons;              // 0x20
    QStringList m_unusedList;                      // 0x24, never used
    QDBusConnection m_systemBus;                   // 0x28
    QDBusMessage m_searchMessage;                  // 0x2c
    void *m_unused;                                // 0x30, always 0
    MLabel *m_gpsDeviceLabel;                      // 0x34, never shown
    MStylableWidget *m_spacer;                     // 0x38, never shown
    MLayout *m_layout;                             // 0x3c
    MLayout *m_switchLayout;                       // 0x40, stays empty
    MLayout *m_comboBoxLayout;                     // 0x44
    MLinearLayoutPolicy *m_landscapePolicy;        // 0x48, stays empty
    MLinearLayoutPolicy *m_portraitPolicy;         // 0x4c
    MLinearLayoutPolicy *m_landscapeSwitchPolicy;  // 0x50
    MLinearLayoutPolicy *m_portraitSwitchPolicy;   // 0x54
    MLinearLayoutPolicy *m_landscapeComboBoxPolicy;// 0x58
    MLinearLayoutPolicy *m_portraitComboBoxPolicy; // 0x5c
    SettingsInterface *m_settingsInterface;        // 0x60
    QString m_externalName;                        // 0x64
    QString m_externalAddress;                     // 0x68
};

#endif
