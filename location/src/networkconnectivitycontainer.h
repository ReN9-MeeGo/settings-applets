#ifndef NETWORKCONNECTIVITYCONTAINER_H
#define NETWORKCONNECTIVITYCONTAINER_H

#include <MContainer>
#include <QList>
#include <QString>

class LocationSettingsListItem;
class MButton;
class MLabel;
class MLayout;
class MLinearLayoutPolicy;
class QGraphicsItem;
class SettingsInterface;

class NetworkConnectivityContainer : public MContainer    // sizeof 0x3c
{
    Q_OBJECT

public:
    explicit NetworkConnectivityContainer(QGraphicsItem *parent = 0);
    virtual ~NetworkConnectivityContainer();

    virtual void createContent();
    void buildPortraitLayout();
    void buildLandscapeLayout();

signals:
    void networkConnectivitySwitchButtonClicked(bool checked);

public slots:
    void onLocationSettingsSwitchButtonToggled(bool checked);
    void onLocationSettingsChanged(QString key);

private:
    QList<MButton *> m_switchButtons;         // 0x1c
    void *m_unused;                           // 0x20, never set
    MLabel *m_enableLabel;                    // 0x24, never shown
    LocationSettingsListItem *m_contentItem;  // 0x28
    MLayout *m_layout;                        // 0x2c
    MLinearLayoutPolicy *m_landscapePolicy;   // 0x30
    MLinearLayoutPolicy *m_portraitPolicy;    // 0x34
    SettingsInterface *m_settingsInterface;   // 0x38
};

#endif
