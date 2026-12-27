#include "satellitepositioningcontainer.h"

#include <MButton>
#include <MComboBox>
#include <MLabel>
#include <MLayout>
#include <MLinearLayoutPolicy>
#include <MStylableWidget>
#include <MWidgetCreator>
#include <QDebug>
#include <iostream>
#include <stdlib.h>

#include "settingsinterface.h"

// exported and never used
bool testInternalGPSDisabled = true;

M_REGISTER_WIDGET(SatellitePositioningContainer)

void SatellitePositioningContainer::onLocationSettingsChanged(QString key)
{
    qDebug() << "SatellitePositioningContainer::onLocationSettingsChanged( key = " << key << ")" << "\n";
}

void SatellitePositioningContainer::buildLandscapeLayout()
{
    qDebug() << "SatellitePositioningContainer::buildlandscapeLayout" << "\n";
}

void SatellitePositioningContainer::onLocationSettingsButtonClicked()
{
    qDebug() << "SatellitePositioningContainer::onLocationSettingsButtonClicked( )  QObject::sender() = "
             << QObject::sender() << "\n";
}

void SatellitePositioningContainer::onLocationSettingsButtonActivated(int index)
{
    qDebug() << "SatellitePositioningContainer::onLocationSettingsButtonActivated( index = " << index
             << " ) QObject::sender() = " << QObject::sender() << "\n";

    if (QObject::sender()->objectName() == QString("ls_gps_device_button")) {
        qDebug() << "SatellitePositioningContainer::onLocationSettingsButtonClicked ls_gps_device_button" << "\n";
        emit gpsDeviceButtonClicked();
    } else {
        qDebug() << "SatellitePositioningContainer::onLocationSettingsButtonClicked QObject::sender not recognized" << "\n";
        qWarning() << "SatellitePositioningContainer::onLocationSettingsButtonClicked QObject::sender not recognized";
#ifndef NON_MATCHING
        exit(1);
#else
        return;
#endif
    }

    if (index == 0) {
        if (!m_settingsInterface->getValue("InternalGpsDisabled").toBool())
            m_settingsInterface->setValue("SatellitePositioningInternal", true);
        else if (m_comboBoxes[0]->count() == 1)
            onPairNewDeviceButtonClicked();
    } else if (index == m_comboBoxes[0]->count() - 2) {
        m_settingsInterface->setValue("SatellitePositioningInternal", false);
    } else if (index == m_comboBoxes[0]->count() - 1) {
        onPairNewDeviceButtonClicked();
    }
}

SatellitePositioningContainer::SatellitePositioningContainer(QGraphicsItem *parent)
    : MContainer(parent),
      m_systemBus(QDBusConnection::systemBus()),
      m_unused(0),
      m_gpsDeviceLabel(0),
      m_layout(0),
      m_switchLayout(0),
      m_comboBoxLayout(0),
      m_landscapePolicy(0),
      m_portraitPolicy(0),
      m_landscapeSwitchPolicy(0),
      m_portraitSwitchPolicy(0),
      m_landscapeComboBoxPolicy(0),
      m_portraitComboBoxPolicy(0),
      m_settingsInterface(0)
{
    qDebug() << "SatellitePositioningContainer::SatellitePositioningContainer()" << "\n";

    m_settingsInterface = new SettingsInterface;
    m_settingsInterface->setObjectName("ls_settings_interface");
    createContent();

    connect(m_settingsInterface, SIGNAL(valueChanged(QString)), this, SLOT(onLocationSettingsChanged(QString)));
    for (int i = 0; i < m_comboBoxes.count(); ++i)
        connect(m_comboBoxes[i], SIGNAL(activated(int)), this, SLOT(onLocationSettingsButtonActivated(int)));
    for (int i = 0; i < m_switchButtons.count(); ++i)
        connect(m_switchButtons[i], SIGNAL(toggled( bool )), this, SLOT(onLocationSettingsSwitchButtonToggled( bool )));

    buildLandscapeLayout();
    m_layout->setLandscapePolicy(m_landscapePolicy);
    m_switchLayout->setLandscapePolicy(m_landscapeSwitchPolicy);
    m_comboBoxLayout->setLandscapePolicy(m_landscapeComboBoxPolicy);
    buildPortraitLayout();
    m_layout->setPortraitPolicy(m_portraitPolicy);
    m_switchLayout->setPortraitPolicy(m_portraitSwitchPolicy);
    m_comboBoxLayout->setPortraitPolicy(m_portraitComboBoxPolicy);
    centralWidget()->setLayout(m_layout);

    init();
}

SatellitePositioningContainer::~SatellitePositioningContainer()
{
    qDebug() << "SatellitePositioningContainer::~SatellitePositioningContainer()" << "\n";
    delete m_settingsInterface;
    m_settingsInterface = 0;
}

void SatellitePositioningContainer::init()
{
#ifndef NON_MATCHING
    // The braces are missing in the original too: the messages come always.
#endif
    if (!m_systemBus.isConnected())
#ifndef NON_MATCHING
        QDBusMessage();
    qDebug() << "Cannot connect to the D-Bus system bus.";
    qWarning() << "Cannot connect to the D-Bus system bus.";
#else
        qWarning() << "Cannot connect to the D-Bus system bus.";
#endif

    qDebug() << "SatellitePositioningContainer::onPairNewDeviceButtonClicked systemBus.connect(...)" << "\n";
    m_systemBus.connect("com.nokia.bt_ui", "/com/nokia/bt_ui", "com.nokia.bt_ui", "search_result",
                        this, SLOT(onPairNewDeviceDone(QString, QString)));
    m_searchMessage = QDBusMessage::createMethodCall("com.nokia.bt_ui", "/com/nokia/bt_ui", "com.nokia.bt_ui",
                                                     "show_search_dlg");
    m_searchMessage << "" << "" << QStringList() << "require";
}

void SatellitePositioningContainer::createContent()
{
    qDebug() << "SatellitePositioningContainer::createContent()" << "\n";
    setObjectName("ls_satellite_positioning_container");
    setHeaderVisible(false);
    setTitle(qtTrId("qtn_locfw_satellite_positioning"));

    m_gpsDeviceLabel = new MLabel(qtTrId("qtn_locfw_gps_device"));
    m_gpsDeviceLabel->setObjectName("ls_select_gps_device_label");
    m_gpsDeviceLabel->setStyleName("CommonLargeHeaderInverted");
    m_gpsDeviceLabel->setWrapMode(QTextOption::WordWrap);
    m_gpsDeviceLabel->setWordWrap(true);
    m_gpsDeviceLabel->setTextElide(false);

    m_switchButtons.append(new MButton);
    m_switchButtons[0]->setObjectName("ls_satellite_positioning_switch_button");
    m_switchButtons[0]->setStyleName("CommonRightSwitchInverted");
    m_switchButtons[0]->setViewType(MButton::switchType);
    m_switchButtons[0]->setCheckable(true);
    m_switchButtons[0]->setChecked(m_settingsInterface->getValue("SatellitePositioning").toBool());

    m_spacer = new MStylableWidget;
    m_spacer->setObjectName("ls_gps_device_button_spacer");
    m_spacer->setStyleName("CommonSpacer");

    m_comboBoxes.append(new MComboBox);
    m_comboBoxes[0]->itemModel()->setHeaderData(0, Qt::Horizontal, qtTrId("qtn_locfw_select_gps_device"));
    m_comboBoxes[0]->setIconVisible(false);
    m_comboBoxes[0]->setObjectName("ls_gps_device_button");
    m_comboBoxes[0]->setStyleName("CommonComboBoxInverted");
    m_comboBoxes[0]->setTitle(qtTrId("qtn_locfw_gpsdevice"));
    m_comboBoxes[0]->clear();

    qDebug() << "SatellitePositioningContainer::createContent() InternalGpsDisabled = "
             << m_settingsInterface->getValue("InternalGpsDisabled").toBool() << "\n";
    if (!m_settingsInterface->getValue("InternalGpsDisabled").toBool())
        m_comboBoxes[0]->addItem(qtTrId("qtn_locfw_internalgps"));
    else
        m_settingsInterface->setValue("SatellitePositioningInternal", false);

    m_externalName = m_settingsInterface->getValue("SatellitePositioningExternalName").toString();
    if (!m_externalName.isEmpty()) {
        m_comboBoxes[0]->addItem(m_externalName);
        m_comboBoxes[0]->addItem(qtTrId("qtn_locfw_select_another_external_gps"));
    } else {
        m_comboBoxes[0]->addItem(qtTrId("qtn_locfw_select_external_gps_device"));
    }

    if (m_settingsInterface->getValue("SatellitePositioningInternal").toBool())
        m_comboBoxes[0]->setCurrentIndex(0);
    else if (!m_settingsInterface->getValue("InternalGpsDisabled").toBool())
        m_comboBoxes[0]->setCurrentIndex(1);
    else
        m_comboBoxes[0]->setCurrentIndex(0);

    m_layout = new MLayout;
    m_landscapePolicy = new MLinearLayoutPolicy(m_layout, Qt::Vertical);
    m_portraitPolicy = new MLinearLayoutPolicy(m_layout, Qt::Vertical);

    m_switchLayout = new MLayout;
    m_landscapeSwitchPolicy = new MLinearLayoutPolicy(m_switchLayout, Qt::Horizontal);
    m_portraitSwitchPolicy = new MLinearLayoutPolicy(m_switchLayout, Qt::Horizontal);

    m_comboBoxLayout = new MLayout;
    m_landscapeComboBoxPolicy = new MLinearLayoutPolicy(m_comboBoxLayout, Qt::Horizontal);
    m_portraitComboBoxPolicy = new MLinearLayoutPolicy(m_comboBoxLayout, Qt::Horizontal);
}

void SatellitePositioningContainer::onLocationSettingsButtonCurrentIndexChanged(int index)
{
    qDebug() << "SatellitePositioningContainer::onLocationSettingsButtonCurrentIndexChanged( index = " << index
             << " )  QObject::sender() = " << QObject::sender() << "\n";
}

void SatellitePositioningContainer::onLocationSettingsSwitchButtonToggled(bool checked)
{
    qDebug() << "SatellitePositioningContainer::onLocationSettingsSwitchButtonToggled( checked = " << checked << "  )"
             << "  QObject::sender() = " << QObject::sender() << "\n";

    if (QObject::sender()->objectName() == QString("ls_satellite_positioning_switch_button")) {
        m_comboBoxes[0]->setEnabled(true);
        if (m_settingsInterface->setValue("SatellitePositioning", checked)) {
            emit satellitePositioningSwitchButtonClicked(checked);
        } else {
            qWarning() << "SatellitePositioningContainer::onLocationSettingsSwitchButtonToggled ls_satellite_positioning_switch_button value not set";
            m_switchButtons[0]->setChecked(!checked);
        }
    }
}

void SatellitePositioningContainer::buildPortraitLayout()
{
    qDebug() << "SatellitePositioningContainer::buildPortraitLayout" << "\n";
    m_portraitPolicy->setOrientation(Qt::Vertical);
    m_portraitSwitchPolicy->setOrientation(Qt::Horizontal);
    m_portraitComboBoxPolicy->insertItem(0, m_comboBoxes[0]);
    m_portraitPolicy->insertItem(0, m_comboBoxLayout);
}

void SatellitePositioningContainer::onPairNewDeviceDone(QString address, QString name)
{
    qDebug() << "SatellitePositioningContainer::onPairNewDeviceDone(" << "address = " << address
             << "name = " << name << ")" << "\n";

    if (address.isEmpty()) {
        qDebug() << "Reponse is empty";
        switch (m_comboBoxes[0]->count()) {
        case 0:
            qWarning("GPS device item list is empty");
            break;
        case 1:
            m_comboBoxes[0]->setCurrentIndex(0);
            m_comboBoxes[0]->setItemText(0, qtTrId("qtn_locfw_select_external_gps_device"));
            break;
        case 2:
            if (m_settingsInterface->getValue("InternalGpsDisabled").toBool()) {
                m_comboBoxes[0]->setCurrentIndex(0);
                m_comboBoxes[0]->setItemText(1, qtTrId("qtn_locfw_select_another_external_gps"));
            } else {
                m_comboBoxes[0]->setCurrentIndex(0);
                m_comboBoxes[0]->setItemText(1, qtTrId("qtn_locfw_select_external_gps_device"));
            }
            break;
        case 3:
            if (m_settingsInterface->getValue("SatellitePositioningInternal").toBool()) {
                if (m_settingsInterface->getValue("SatellitePositioningExternalName").toString().isEmpty()) {
                    m_comboBoxes[0]->removeItem(1);
                    m_comboBoxes[0]->setCurrentIndex(0);
                    m_comboBoxes[0]->setItemText(1, qtTrId("qtn_locfw_select_external_gps_device"));
                } else {
                    m_comboBoxes[0]->setCurrentIndex(0);
                }
            } else {
                if (m_settingsInterface->getValue("SatellitePositioningExternalName").toString().isEmpty()) {
                    m_comboBoxes[0]->removeItem(1);
                    m_comboBoxes[0]->setCurrentIndex(0);
                    m_comboBoxes[0]->setItemText(1, qtTrId("qtn_locfw_select_external_gps_device"));
                } else {
                    m_comboBoxes[0]->setCurrentIndex(1);
                }
            }
            break;
        default:
            qWarning("count must be [1|2|3] for choice of external GPS with empty external GPS name");
            break;
        }
        return;
    }

    qDebug() << "Changed to use external BT GPS";
    m_settingsInterface->setValue("SatellitePositioningExternalAddress", address);
    m_settingsInterface->setValue("SatellitePositioningInternal", false);
    m_settingsInterface->setValue("SatellitePositioningExternalName", name);

    if (!name.isEmpty()) {
        qDebug() << "SatellitePositioningContainer::onPairNewDeviceDone()  external GPS Device returned address is non-empty";
        switch (m_comboBoxes[0]->count()) {
        case 0:
            qWarning("GPS device item list is empty");
            qDebug() << "SatellitePositioningContainer::onPairNewDeviceDone() case 0: non-empty external BT GPS name returned, was 0 list items";
            qDebug() << "name = " << name;
            qDebug() << "address = " << address;
            break;
        case 1:
            qDebug() << "SatellitePositioningContainer::onPairNewDeviceDone() case 1: non-empty external BT GPS name returned, was 1 list items";
            qDebug() << "name = " << name;
            qDebug() << "address = " << address;
            m_externalName = name;
            m_externalAddress = address;
            m_comboBoxes[0]->insertItem(0, name);
            m_comboBoxes[0]->setCurrentIndex(0);
            m_comboBoxes[0]->setItemText(1, qtTrId("qtn_locfw_select_another_external_gps"));
            break;
        case 2:
            qDebug() << "SatellitePositioningContainer::onPairNewDeviceDone() case 2: non-empty external BT GPS name returned, was 2 list items";
            qDebug() << "name = " << name;
            qDebug() << "address = " << address;
            m_externalName = name;
            m_externalAddress = address;
            if (m_settingsInterface->getValue("InternalGpsDisabled").toBool()) {
                m_comboBoxes[0]->setItemText(0, name);
                m_comboBoxes[0]->setCurrentIndex(0);
                m_comboBoxes[0]->setItemText(1, qtTrId("qtn_locfw_select_another_external_gps"));
            } else {
                m_comboBoxes[0]->insertItem(1, name);
                m_comboBoxes[0]->setCurrentIndex(1);
                m_comboBoxes[0]->setItemText(2, qtTrId("qtn_locfw_select_another_external_gps"));
            }
            break;
        case 3:
            qDebug() << "SatellitePositioningContainer::onPairNewDeviceDone() case 23: non-empty external BT GPS name returned, was 3 list items";
            qDebug() << "name = " << name;
            qDebug() << "address = " << address;
            m_externalName = name;
            m_externalAddress = address;
            m_comboBoxes[0]->setItemText(1, name);
            m_comboBoxes[0]->setCurrentIndex(1);
            m_comboBoxes[0]->setItemText(2, qtTrId("qtn_locfw_select_another_external_gps"));
            break;
        default:
            qWarning("count must be [1|2|3] for choice of external GPS with non-empty external GPS name");
            break;
        }
    }
}

void SatellitePositioningContainer::onPairNewDeviceButtonClicked()
{
    qDebug() << "SatellitePositioningContainer::onPairNewDeviceButtonClic ked" << "\n";
    qDebug() << "SatellitePositioningContainer::onPairNewDeviceButtonClicked systemBus.call(" << m_searchMessage << ")" << "\n";
    m_systemBus.call(m_searchMessage);
}
