#ifndef LOCATIONSETTINGSWIDGET_H
#define LOCATIONSETTINGSWIDGET_H

#include <DcpStylableWidget>

class DcpWidget;
class MApplicationWindow;
class MLabel;
class MSeparator;
class MStylableWidget;
class NetworkConnectivityContainer;
class NetworkPositioningContainer;
class SatellitePositioningContainer;
class SettingsInterface;

class LocationSettingsWidget : public DcpStylableWidget    // sizeof 0x48
{
    Q_OBJECT

public:
    enum PageType { PageMain };    // name guessed

    explicit LocationSettingsWidget(DcpWidget *parent = 0);
    virtual ~LocationSettingsWidget();

    void initWidget();
    void appear(MApplicationWindow *applicationWindow, LocationSettingsWidget::PageType pageType);
    void changeWidgetPage(int widgetId);

private:
    void *m_unused;                                        // 0x20, never set
    MStylableWidget *m_topSpacer;                          // 0x24
    MLabel *m_titleLabel;                                  // 0x28
    MSeparator *m_titleSeparator;                          // 0x2c
    MStylableWidget *m_networkPositioningSpacer;           // 0x30
    NetworkPositioningContainer *m_networkPositioning;     // 0x34
    NetworkConnectivityContainer *m_networkConnectivity;   // 0x38
    MSeparator *m_separator;                               // 0x3c, never added to the layout
    SatellitePositioningContainer *m_satellitePositioning; // 0x40
    SettingsInterface *m_settingsInterface;                // 0x44
};

#endif
