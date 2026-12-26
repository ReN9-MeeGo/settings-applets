#ifndef NETWORKPOSITIONINGCONTAINER_H
#define NETWORKPOSITIONINGCONTAINER_H

#include <MContainer>
#include <QList>
#include <QString>

class LocationSettingsListItem;
class MButton;
class MLayout;
class MLinearLayoutPolicy;
class MSeparator;
class QGraphicsItem;
class SettingsInterface;

class NetworkPositioningContainer : public MContainer    // sizeof 0x4c
{
    Q_OBJECT

public:
    explicit NetworkPositioningContainer(QGraphicsItem *parent = 0);
    virtual ~NetworkPositioningContainer();

    virtual void createContent();
    void buildPortraitLayout();
    void buildLandscapeLayout();

signals:
    void positioningSwitchButtonClicked(bool checked);

public slots:
    void onLocationSettingsSwitchButtonToggled(bool checked);
    void onLocationSettingsChanged(QString key);

private:
    QList<MButton *> m_switchButtons;              // 0x1c
    void *m_unused1;                               // 0x20, always 0
    void *m_unused2;                               // 0x24, always 0
    MSeparator *m_separator;                       // 0x28, never shown
    LocationSettingsListItem *m_contentItem;       // 0x2c
    MLayout *m_layout;                             // 0x30
    MLayout *m_contentLayout;                      // 0x34
    MLinearLayoutPolicy *m_landscapePolicy;        // 0x38
    MLinearLayoutPolicy *m_portraitPolicy;         // 0x3c
    MLinearLayoutPolicy *m_landscapeContentPolicy; // 0x40
    MLinearLayoutPolicy *m_portraitContentPolicy;  // 0x44
    SettingsInterface *m_settingsInterface;        // 0x48
};

#endif
