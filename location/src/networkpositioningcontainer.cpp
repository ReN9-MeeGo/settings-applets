#include "networkpositioningcontainer.h"

#include "locationsettingslistitem.h"
#include "settingsinterface.h"

#include <MButton>
#include <MLabel>
#include <MLayout>
#include <MLinearLayoutPolicy>
#include <MSeparator>
#include <MWidgetCreator>
#include <QDebug>

M_REGISTER_WIDGET(NetworkPositioningContainer)

void NetworkPositioningContainer::onLocationSettingsChanged(QString key)
{
    qDebug() << "NetworkPositioningContainer::onLocationSettingsChanged() key =" << key << ")" << "\n";

    if (key == "NetworkConnectivity" && m_settingsInterface->getValue("SuplForced").toBool()) {
        qDebug() << "NetworkPositioningContainer::onLocationSettingsChanged() NetworkConnectivity && SuplForced";
        buildPortraitLayout();
        buildLandscapeLayout();
    }
}

void NetworkPositioningContainer::onLocationSettingsSwitchButtonToggled(bool checked)
{
    qDebug() << "NetworkPositioningContainer::onLocationSettingsSwitchButtonToggled( checked = " << checked << "  )"
             << "  QObject::sender() = " << QObject::sender() << "\n";

    if (QObject::sender()->objectName() == QString("ls_positioning_switch_button")) {
        if (m_settingsInterface->setValue("Positioning", checked))
            emit positioningSwitchButtonClicked(checked);
        else
            qDebug() << "NetworkPositioningContainer::onLocationSettingsSwitchButtonToggled ls_positioning_switch_button value not set";
    } else {
        qDebug() << "LocationSettingsPage::onLocationSettingsSwitchButtonClicked QObject::sender not recognized" << "\n";
        qWarning() << "LocationSettingsPage::onLocationSettingsSwitchButtonClicked QObject::sender not recognized";
    }
}

NetworkPositioningContainer::~NetworkPositioningContainer()
{
    qDebug() << "NetworkPositioningContainer::~NetworkPositioningContainer()" << "\n";
    if (m_settingsInterface) {
        delete m_settingsInterface;
        m_settingsInterface = 0;
    }
}

NetworkPositioningContainer::NetworkPositioningContainer(QGraphicsItem *parent)
    : MContainer(parent),
      m_unused1(0),
      m_unused2(0),
      m_contentItem(0),
      m_layout(0),
      m_contentLayout(0),
      m_landscapePolicy(0),
      m_portraitPolicy(0),
      m_landscapeContentPolicy(0),
      m_portraitContentPolicy(0)
{
    qDebug() << "NetworkPositioningContainer::NetworkPositioningContainer()" << "\n";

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
    centralWidget()->setLayout(m_layout);
}

void NetworkPositioningContainer::createContent()
{
    qDebug() << "NetworkPositioningContainer::createContent()" << "\n";
    setObjectName("ls_network_positioning_container");
    setHeaderVisible(false);
    setTitle(qtTrId("qtn_locfw_networkpositioning"));

    m_contentItem = new LocationSettingsListItem;
    m_contentItem->setObjectName("ls_use_positioning_content_item");
    m_contentItem->setTitle(qtTrId("qtn_locfw_enable_positioning"));
    m_contentItem->titleLabelWidget()->setObjectName("ls_positioning_content_item_title");
    m_contentItem->titleLabelWidget()->setStyleName("CommonTitleInverted");
    m_contentItem->titleLabelWidget()->setWrapMode(QTextOption::WordWrap);
    m_contentItem->titleLabelWidget()->setWordWrap(true);
    m_contentItem->titleLabelWidget()->setTextElide(false);
    m_contentItem->setSubtitle(qtTrId("qtn_locfw_positioning_description"));
    m_contentItem->subtitleLabelWidget()->setObjectName("ls_positioning_content_item_subtitle");
    m_contentItem->subtitleLabelWidget()->setStyleName("CommonSubTextInverted");
    m_contentItem->subtitleLabelWidget()->setWrapMode(QTextOption::WordWrap);
    m_contentItem->subtitleLabelWidget()->setWordWrap(true);
    m_contentItem->subtitleLabelWidget()->setTextElide(false);

    m_switchButtons.append(new MButton);
    m_switchButtons[0]->setObjectName("ls_positioning_switch_button");
    m_switchButtons[0]->setStyleName("CommonRightSwitchInverted");
    m_switchButtons[0]->setViewType(MButton::switchType);
    m_switchButtons[0]->setCheckable(true);
    m_switchButtons[0]->setChecked(m_settingsInterface->getValue("Positioning").toBool());

    m_separator = new MSeparator;
    m_separator->setObjectName("ls_network_positioning_separator");
    m_separator->setStyleName("CommonSpacer");

    m_layout = new MLayout;
    m_portraitPolicy = new MLinearLayoutPolicy(m_layout, Qt::Vertical);
    m_landscapePolicy = new MLinearLayoutPolicy(m_layout, Qt::Vertical);

    m_contentLayout = new MLayout;
    m_portraitContentPolicy = new MLinearLayoutPolicy(m_contentLayout, Qt::Horizontal);
    m_landscapeContentPolicy = new MLinearLayoutPolicy(m_contentLayout, Qt::Horizontal);
}

void NetworkPositioningContainer::buildPortraitLayout()
{
    qDebug() << "NetworkPositioningContainer::buildPortraitLayout" << "\n";
    setStyleName("CommonLargePanelInverted");
    m_portraitContentPolicy->setOrientation(Qt::Horizontal);
    m_portraitContentPolicy->insertItem(0, m_contentItem);
    m_portraitContentPolicy->insertItem(1, m_switchButtons[0]);
    // The landscape policy again, in the original too; both are vertical already.
    m_landscapePolicy->setOrientation(Qt::Vertical);
    m_portraitPolicy->insertItem(0, m_contentLayout);
}

void NetworkPositioningContainer::buildLandscapeLayout()
{
    qDebug() << "NetworkPositioningContainer::buildlandscapeLayout" << "\n";
    setStyleName("CommonPanelInverted");
    m_landscapeContentPolicy->setOrientation(Qt::Horizontal);
    m_landscapeContentPolicy->insertItem(0, m_contentItem);
    m_landscapeContentPolicy->insertItem(1, m_switchButtons[0]);
    m_landscapePolicy->setOrientation(Qt::Vertical);
    m_landscapePolicy->insertItem(0, m_contentLayout);
}
