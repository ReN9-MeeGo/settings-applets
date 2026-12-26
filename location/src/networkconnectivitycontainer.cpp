#include "networkconnectivitycontainer.h"

#include "locationsettingslistitem.h"
#include "settingsinterface.h"

#include <MButton>
#include <MLabel>
#include <MLayout>
#include <MLinearLayoutPolicy>
#include <MWidgetCreator>
#include <QDebug>

M_REGISTER_WIDGET(NetworkConnectivityContainer)

void NetworkConnectivityContainer::onLocationSettingsSwitchButtonToggled(bool checked)
{
    qDebug() << "NetworkConnectivityContainer::onLocationSettingsSwitchButtonToggled( checked = " << checked << "  )"
             << "  QObject::sender() = " << QObject::sender() << "\n";

    if (QObject::sender()->objectName() == QString("ls_network_connectivity_switch_button")) {
        if (m_settingsInterface->setValue("NetworkConnectivity", checked))
            emit networkConnectivitySwitchButtonClicked(checked);
        else
            qDebug() << "NetworkConnectivityContainer::onLocationSettingsTextEdittextChanged ls_network_connectivity_switch_button value not set";
    } else {
        qDebug() << "LocationSettingsPage::onLocationSettingsSwitchButtonClicked QObject::sender not recognized" << "\n";
        qWarning() << "LocationSettingsPage::onLocationSettingsSwitchButtonClicked QObject::sender not recognized";
    }
}

NetworkConnectivityContainer::NetworkConnectivityContainer(QGraphicsItem *parent)
    : MContainer(parent),
      m_enableLabel(0),
      m_layout(0),
      m_landscapePolicy(0),
      m_portraitPolicy(0)
{
    qDebug() << "NetworkConnectivityContainer::NetworkConnectivityContainer()" << "\n";

    m_settingsInterface = new SettingsInterface;
    m_settingsInterface->setObjectName("ls_settings_interface");
    createContent();

    connect(m_settingsInterface, SIGNAL(valueChanged(QString)), this, SLOT(onLocationSettingsChanged(QString)));
    for (int i = 0; i < m_switchButtons.count(); ++i)
        connect(m_switchButtons[i], SIGNAL(toggled( bool )), this, SLOT(onLocationSettingsSwitchButtonToggled( bool )));

    buildLandscapeLayout();
    m_layout->setLandscapePolicy(m_landscapePolicy);
    buildPortraitLayout();
    m_layout->setPortraitPolicy(m_portraitPolicy);
}

void NetworkConnectivityContainer::createContent()
{
    qDebug() << "NetworkConnectivityContainer::createContent()" << "\n";
    setObjectName("ls_network_connectivity_container");
    setHeaderVisible(false);
    setTitle(qtTrId("qtn_locfw_networkconnectivity"));

    m_enableLabel = new MLabel(qtTrId("qtn_locfw_enable_cellular"));
    m_enableLabel->setObjectName("ls_enable_cellular_data_connection_label");
    m_enableLabel->setStyleName("CommonTitleInverted");
    m_enableLabel->setWrapMode(QTextOption::WordWrap);
    m_enableLabel->setWordWrap(true);
    m_enableLabel->setTextElide(false);

    m_contentItem = new LocationSettingsListItem;
    m_contentItem->setObjectName("ls_enable_cellular_data_connection_contentitem");
    m_contentItem->setTitle(qtTrId("qtn_locfw_enable_cellular"));
    m_contentItem->titleLabelWidget()->setObjectName("ls_network_connectivity_content_item_title");
    m_contentItem->titleLabelWidget()->setStyleName("CommonTitleInverted");
    m_contentItem->titleLabelWidget()->setWrapMode(QTextOption::WordWrap);
    m_contentItem->titleLabelWidget()->setWordWrap(true);
    m_contentItem->titleLabelWidget()->setTextElide(false);
    m_contentItem->setSubtitle(qtTrId("qtn_locfw_cellular_description"));
    m_contentItem->subtitleLabelWidget()->setObjectName("ls_network_connectivity_content_item_subtitle");
    m_contentItem->subtitleLabelWidget()->setStyleName("CommonSubTextInverted");
    m_contentItem->subtitleLabelWidget()->setWrapMode(QTextOption::WordWrap);
    m_contentItem->subtitleLabelWidget()->setWordWrap(true);
    m_contentItem->subtitleLabelWidget()->setTextElide(false);

    m_switchButtons.append(new MButton);
    m_switchButtons[0]->setObjectName("ls_network_connectivity_switch_button");
    m_switchButtons[0]->setStyleName("CommonRightSwitchInverted");
    m_switchButtons[0]->setViewType(MButton::switchType);
    m_switchButtons[0]->setCheckable(true);
    m_switchButtons[0]->setChecked(m_settingsInterface->getValue("NetworkConnectivity").toBool());

    m_layout = new MLayout;
    centralWidget()->setLayout(m_layout);
    m_portraitPolicy = new MLinearLayoutPolicy(m_layout, Qt::Horizontal);
    m_landscapePolicy = new MLinearLayoutPolicy(m_layout, Qt::Horizontal);
}

void NetworkConnectivityContainer::buildPortraitLayout()
{
    qDebug() << "NetworkConnectivityContainer::buildPortraitLayout" << "\n";
    setStyleName("CommonLargePanelInverted");
    m_portraitPolicy->setOrientation(Qt::Horizontal);
    m_portraitPolicy->insertItem(0, m_contentItem);
    m_portraitPolicy->insertItem(1, m_switchButtons[0]);
}

void NetworkConnectivityContainer::buildLandscapeLayout()
{
    qDebug() << "NetworkConnectivityContainer::buildlandscapeLayout" << "\n";
    setStyleName("CommonPanelInverted");
    m_landscapePolicy->setOrientation(Qt::Horizontal);
    m_landscapePolicy->insertItem(0, m_contentItem);
    m_landscapePolicy->insertItem(1, m_switchButtons[0]);
}

void NetworkConnectivityContainer::onLocationSettingsChanged(QString key)
{
    qDebug() << "NetworkConnectivityContainer::onLocationSettingsChanged( Key =" << key << ")" << "\n";
}

NetworkConnectivityContainer::~NetworkConnectivityContainer()
{
    qDebug() << "NetworkConnectivityContainer::~NetworkConnectivityContainer()" << "\n";
    if (m_settingsInterface) {
        delete m_settingsInterface;
        m_settingsInterface = 0;
    }
}
