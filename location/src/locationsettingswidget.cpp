#include "locationsettingswidget.h"

#include "networkconnectivitycontainer.h"
#include "networkpositioningcontainer.h"
#include "satellitepositioningcontainer.h"
#include "settingsinterface.h"

#include <DcpWidget>
#include <MApplication>
#include <MApplicationWindow>
#include <MLabel>
#include <MLayout>
#include <MLinearLayoutPolicy>
#include <MLocale>
#include <MSeparator>
#include <MWidgetCreator>
#include <QDebug>

M_REGISTER_WIDGET_NO_CREATE(LocationSettingsWidget)

LocationSettingsWidget::LocationSettingsWidget(DcpWidget *parent)
    : DcpStylableWidget(parent)
{
    qDebug() << "LocationSettingsWidget::LocationSettingsWidget( parent = " << parent << ") " << "\n";
    setObjectName("ls_location_settings_widget");
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::MinimumExpanding);

    MLocale locale;
    locale.installTrCatalog("locationsettings");
    MLocale::setDefault(locale);

    initWidget();
}

void LocationSettingsWidget::initWidget()
{
    qDebug() << "LocationSettingsWidget::initWidget() " << "\n";

    MLayout *mainLayout = new MLayout;
    mainLayout->setAnimation(0);
    MLinearLayoutPolicy *policy = new MLinearLayoutPolicy(mainLayout, Qt::Vertical);
    mainLayout->setPolicy(policy);

    if (MApplication::appName() == QString("locationsettingsappletrunner"))
        qDebug() << "LocationSettingsWidget::initWidget   MApplication::appName() =  " << MApplication::appName() << "\n";
    else
        qDebug() << "LocationSettingsWidget::initWidget   MApplication::appName() =  " << MApplication::appName() << "\n";

    m_settingsInterface = new SettingsInterface;
    m_settingsInterface->setObjectName("ls_location_settings_widget_settings_interface");

    m_topSpacer = new MStylableWidget;
    m_topSpacer->setObjectName("ls_positioning_label_spacer");
    m_topSpacer->setStyleName("CommonLargeSpacer");

    m_titleLabel = new MLabel(qtTrId("qtn_locfw_positioning"));
    m_titleLabel->setObjectName("ls_positioning_label");
    m_titleLabel->setStyleName("CommonHeaderInverted");
    m_titleLabel->setWrapMode(QTextOption::WordWrap);
    m_titleLabel->setWordWrap(true);
    policy->addItem(m_titleLabel);
    policy->setContentsMargins(0, 0, 0, 0);

    m_titleSeparator = new MSeparator;
    m_titleSeparator->setObjectName("ls_positioning_label_separator");
    m_titleSeparator->setStyleName("CommonHeaderDividerInverted");
    policy->addItem(m_titleSeparator);

    m_networkPositioningSpacer = new MStylableWidget;
    m_networkPositioningSpacer->setObjectName("ls_network_positioning_label_spacer");
    m_networkPositioningSpacer->setStyleName("CommonSpacer");
    policy->addItem(m_networkPositioningSpacer);

    m_networkPositioning = new NetworkPositioningContainer;
    policy->addItem(m_networkPositioning);
    m_networkPositioning->onLocationSettingsChanged("CellularPositioning");

    m_networkConnectivity = new NetworkConnectivityContainer;
    policy->addItem(m_networkConnectivity);
    m_networkConnectivity->onLocationSettingsChanged("NetworkConnectivity");

    m_separator = new MSeparator;
    m_separator->setObjectName("ls_positioning_label_separator");
    m_separator->setStyleName("CommonHeaderDivider");

    m_satellitePositioning = new SatellitePositioningContainer;
    m_satellitePositioning->setStyleName("CommonPanelInverted");
    policy->addItem(m_satellitePositioning);
    m_satellitePositioning->onLocationSettingsChanged("SatellitePositioningInternal");

    policy->addStretch();

    qDebug() << "LocationSettingsWidget::initWidget  setLayout(mainLayout)" << "\n";
    setLayout(mainLayout);
}

LocationSettingsWidget::~LocationSettingsWidget()
{
    qDebug() << "LocationSettingsWidget::~LocationSettingsWidget  " << "\n";
}

void LocationSettingsWidget::appear(MApplicationWindow *applicationWindow, LocationSettingsWidget::PageType pageType)
{
    qDebug() << "LocationSettingsWidget::appear( applicationWindow = " << applicationWindow << " , "
             << "pageType = " << pageType << ")" << " \n";
}

void LocationSettingsWidget::changeWidgetPage(int widgetId)
{
    qDebug() << "LocationSettingsWidget::changeWidgetPage( widgetId = " << widgetId << " \n";
    changeWidget(widgetId);
}
