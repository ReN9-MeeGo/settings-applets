#include "settingswidget.h"
#include "shared_settings.h"
#include "drilldownitem.h"
#include "remoteplugininterface.h"
#include "uihelpers.h"
#include <MApplication>
#include <MContainer>
#include <MHelpButton>
#include <MLabel>
#include <MMessageBox>
#include <MPopupList>
#include <MWidgetCreator>
#include <MWindow>
#include <QContactManager>
#include <QContactName>
#include <QContactPhoneNumber>
#include <QDBusMetaType>
#include <QGraphicsLinearLayout>
#include <QStringListModel>
#include <contactpicker.h>
#include <limits.h>

using DeviceLock::DeviceLockEnums;

M_REGISTER_WIDGET_NO_CREATE(SettingsWidget)

#include "settingsstyles.h"

#define LEFT_TO_RIGHT_OVERRIDE QChar(0x202d)

void SettingsWidget::retranslateUi()
{
    if (m_header)
        m_header->setText(qtTrId("qtn_devicelock_devicelock"));
    if (m_optionsContainer)
        m_optionsContainer->setTitle(qtTrId("qtn_devicelock_passcodeoptions"));
    if (m_recoveryContainer)
        m_recoveryContainer->setTitle(qtTrId("qtn_devicelock_passcoderecovery"));
    if (m_remoteContainer)
        m_remoteContainer->setTitle(qtTrId("qtn_devicelock_remote_lock_options"));

    if (m_timeoutItem) {
        m_timeoutItem->setTitle(qtTrId("qtn_devicelock_autolockperiod"));
        if (m_settings.contains(ConfigurationsStr::AutomaticTimeout)) {
            int timeout = m_settings.value(ConfigurationsStr::AutomaticTimeout, INT_MAX).toInt();
            if (timeout == INT_MAX)
                m_timeoutItem->setSubtitle(qtTrId("qtn_devicelock_autolockoff"));
            else if (timeout == 0)
                m_timeoutItem->setSubtitle(qtTrId("qtn_devicelock_noautolock"));
            else
                m_timeoutItem->setSubtitle(qtTrId("qtn_devicelock_afterxminutes").arg(timeout));
        } else {
            m_timeoutItem->setSubtitle(QString());
        }
    }

    if (m_passwordItem) {
        m_passwordItem->setTitle(qtTrId("qtn_devicelock_passcode"));
        if (m_settings.contains(PasswordStr::IsPasswordSet)) {
            if (m_settings.value(PasswordStr::IsPasswordSet).toBool())
                m_passwordItem->setSubtitle(QString(5, QChar(0x2022)));
            else
                m_passwordItem->setSubtitle(qtTrId("qtn_devicelock_notdefined"));
        } else {
            m_passwordItem->setSubtitle(QString());
        }
    }

    if (m_attemptsItem) {
        m_attemptsItem->setTitle(qtTrId("qtn_devicelock_code_max_attempts"));
        if (m_settings.contains(ConfigurationsStr::AllowedFailedAttempts)) {
            uint attempts = m_settings.value(ConfigurationsStr::AllowedFailedAttempts, UINT_MAX).toUInt();
            if (attempts == UINT_MAX)
                m_attemptsItem->setSubtitle(qtTrId("qtn_devicelock_nolimit"));
            else
                m_attemptsItem->setSubtitle(m_locale.formatNumber((int)attempts));
        } else {
            m_attemptsItem->setSubtitle(QString());
        }
    }

    if (m_contactItem) {
        m_contactItem->setTitle(qtTrId("qtn_devicelock_trustedcontact"));
        if (m_settings.contains(ConfigurationsStr::TrustedContact)) {
            QString contact = m_settings.value(ConfigurationsStr::TrustedContact).toString();
            if (contact.isEmpty())
                m_contactItem->setSubtitle(qtTrId("qtn_devicelock_trustedcontactnone"));
            else
                m_contactItem->setSubtitle(localizedContact(contact));
        } else {
            m_contactItem->setSubtitle(QString());
        }
    }
}

void SettingsWidget::createContents(const QList<RemotePluginInterface *> &plugins)
{
    setContentsMargins(0, 0, 0, 0);

    QGraphicsLinearLayout *layout = new QGraphicsLinearLayout(Qt::Vertical, this);
    layout->setSpacing(0);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addItem(createSpacer(SpacerStyle));

    MHelpButton *helpButton = new MHelpButton(QLatin1String("CTX_IDUG_MEEGO_LOCK_SETT.html"), this);
    helpButton->setViewType(MButton::iconType);
    helpButton->setIconID(QLatin1String("icon-s-description-inverse"));
    m_header = createHeader(this, layout, LargeHeaderPanelStyle, HeaderStyle, helpButton);

    m_optionsContainer = createOptionsContainer();
    layout->addItem(m_optionsContainer);
    m_recoveryContainer = createRecoveryContainer();
    layout->addItem(m_recoveryContainer);
    m_remoteContainer = createRemoteContainer(plugins);
    if (m_remoteContainer)
        layout->addItem(m_remoteContainer);
    layout->addItem(createSpacer(QString()));

    retranslateUi();
}

QString SettingsWidget::localizedContact(const QString &contact)
{
    int position = contact.lastIndexOf(LEFT_TO_RIGHT_OVERRIDE);
    if (position < 0)
        return contact;

    QString text = contact;
    text.remove(position + 1, text.size());
    QString number = contact.mid(position + 1);
    number = m_locale.toLocalizedNumbers(number);
    text.append(number);
    return text;
}

void SettingsWidget::setPasswordPrompt()
{
    if (!m_promptVisible) {
        m_promptVisible = true;
        MMessageBox *box = new MMessageBox(qtTrId("qtn_devicelock_lockcodenotdefined_title"),
                                           qtTrId("qtn_devicelock_lockcodenotdefined"),
                                           M::YesButton | M::NoButton);
        box->setParent(this);
        box->setAttribute(Qt::WA_DeleteOnClose, true);
        box->setModal(true);
        connect(box, SIGNAL(finished(int)), this, SLOT(setPasswordPromptFinished(int)), Qt::QueuedConnection);
        connect(box, SIGNAL(destroyed()), this, SLOT(setPasswordPromptFinished()), Qt::QueuedConnection);
        box->appear(MSceneWindow::DestroyWhenDone);
    }
}

void SettingsWidget::changePassword()
{
    if (!m_settings.value(PasswordStr::IsPasswordSet).toBool())
        setPasswordPrompt();
    else
        requestChangeSetting(PasswordStr::NewPassword, QDBusVariant(QString()));
}

void SettingsWidget::changeEraseType()
{
    if (!m_settings.value(PasswordStr::IsPasswordSet).toBool())
        setPasswordPrompt();
    else
        createPopupList(WipeTypePopup);
}

void SettingsWidget::changeAutolockTimeout()
{
    if (!m_settings.value(PasswordStr::IsPasswordSet).toBool())
        setPasswordPrompt();
    else
        createPopupList(AutomaticTimeoutPopup);
}

void SettingsWidget::changeAllowedAttempts()
{
    if (!m_settings.value(PasswordStr::IsPasswordSet).toBool())
        setPasswordPrompt();
    else
        createPopupList(FailedAttemptPopup);
}

MContainer *SettingsWidget::createRemoteContainer(const QList<RemotePluginInterface *> &plugins)
{
    // without a translation there is nothing to show
    if (plugins.isEmpty())
        return 0;
    if (qtTrId("qtn_devicelock_remote_lock_options") == QLatin1String("qtn_devicelock_remote_lock_options"))
        return 0;

    MContainer *container = createContainer(this, ContainerStyle, true);
    container->setObjectName(QLatin1String("RemoteContainer"));
    QGraphicsLinearLayout *layout = new QGraphicsLinearLayout(Qt::Vertical, container->centralWidget());
    layout->setSpacing(0);
    layout->setContentsMargins(0, 0, 0, 0);
    foreach (RemotePluginInterface *plugin, plugins) {
        QGraphicsLayoutItem *item = plugin->item();
        if (item) {
            layout->addItem(createSpacer(SpacerStyle));
            layout->addItem(item);
            layout->setAlignment(item, Qt::AlignCenter);
        }
    }
    return container;
}

void SettingsWidget::changeTrustedContact()
{
    if (!m_settings.value(PasswordStr::IsPasswordSet).toBool())
        setPasswordPrompt();
    else
        createPopupList(TrustedContactPopup);
}

void SettingsWidget::stopRequestChangeSetting()
{
    int count = m_windowIds.size();
    if (count == 0)
        return;
    for (int i = 0; i < count; i++)
        requestChangeSetting(ConfigurationsStr::DeviceState,
                             QDBusVariant(DeviceLockEnums::CancelChainedPrompt), true, true);
}

MContainer *SettingsWidget::createOptionsContainer()
{
    MContainer *container = createContainer(this, ContainerStyle, true);
    container->setObjectName(QLatin1String("OptionsContainer"));

    m_timeoutItem = new DrillDownItem(DrillDownItem::ComboBoxIcon);
    m_timeoutItem->setVisible(true);
    m_timeoutItem->setObjectName(QLatin1String("AutomaticTimeout"));
    connect(m_timeoutItem, SIGNAL(clicked()), this, SLOT(changeAutolockTimeout()));

    m_passwordItem = new DrillDownItem(DrillDownItem::DrillDownIcon);
    m_passwordItem->setVisible(true);
    m_passwordItem->setObjectName(QLatin1String("Password"));
    connect(m_passwordItem, SIGNAL(clicked()), this, SLOT(changePassword()));

    m_attemptsItem = new DrillDownItem(DrillDownItem::ComboBoxIcon);
    m_attemptsItem->setVisible(true);
    m_attemptsItem->setObjectName(QLatin1String("Attempts"));
    connect(m_attemptsItem, SIGNAL(clicked()), this, SLOT(changeAllowedAttempts()));

    QGraphicsLinearLayout *layout = new QGraphicsLinearLayout(Qt::Vertical, container->centralWidget());
    layout->setSpacing(0);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addItem(m_timeoutItem);
    layout->addItem(m_passwordItem);
    layout->addItem(m_attemptsItem);
    return container;
}

SettingsWidget::SettingsWidget(const QList<RemotePluginInterface *> &plugins, QGraphicsWidget *parent)
    : DcpStylableWidget(parent),
      m_timeouts(QList<int>() << INT_MAX << 0 << 5 << 10 << 30 << 60),
      m_attempts(QList<uint>() << UINT_MAX << 10 << 20 << 50),
      m_wipeTypes(QList<int>() << DeviceLockEnums::CleanDeviceWipe << DeviceLockEnums::FullSecureWipe),
      m_promptVisible(false)
{
    setStyleName(PageStyle);
    setVisible(false);

    qDBusRegisterMetaType<QVariantHash>();
    qRegisterMetaType<QModelIndex>("QModelIndex");

    m_deviceLock = new DeviceLock::DeviceLockIf(this);
    connect(m_deviceLock, SIGNAL(settingsChanged(QVariantHash)),
            this, SLOT(settingsChanged(QVariantHash)), Qt::QueuedConnection);
    m_deviceLock->setState(DeviceLockEnums::Device, DeviceLockEnums::Configuration);

    createContents(plugins);
    connect(qApp, SIGNAL(aboutToQuit()), this, SLOT(stopRequestChangeSetting()));
}

SettingsWidget::~SettingsWidget()
{
    stopRequestChangeSetting();
}

void SettingsWidget::requestChangeTrustedPerson(const QString &name, const QString &phone)
{
    // the number is written from left to right after the last bracket
    QString contact = QString(QLatin1String("%1 %2(%3)")).arg(name).arg(LEFT_TO_RIGHT_OVERRIDE)
                          .arg(MLocale::toLatinNumbers(phone));
    requestChangeSetting(ConfigurationsStr::TrustedContact, QDBusVariant(contact));
}

void SettingsWidget::createPopupList(PopupType type)
{
    if (!m_popup) {
        m_popup = new MPopupList();
        m_popup->setModal(true);
        if (!m_popupModel)
            m_popupModel = new QStringListModel(this);
        m_popup->setItemModel(m_popupModel);
        connect(m_popup, SIGNAL(clicked(QModelIndex)),
                this, SLOT(popupSelectionMade(QModelIndex)), Qt::QueuedConnection);
    }

    QStringList texts;
    QList<qint64> values;
    int current = -1;

    if (type == TrustedContactPopup) {
        m_popup->setObjectName(TrustedContactList);
        m_popup->setTitle(qtTrId("qtn_devicelock_trustedcontact"));
        m_popupModel->setObjectName(TrustedContactModel);
        texts << qtTrId("qtn_devicelock_notrustedcontact") << qtTrId("qtn_devicelock_selectnewtrusted");
        QString contact = m_settings.value(ConfigurationsStr::TrustedContact).toString();
        current = contact.isEmpty() ? 0 : -1;
    } else if (type == AutomaticTimeoutPopup) {
        m_popup->setObjectName(TimeoutList);
        m_popup->setTitle(qtTrId("qtn_devicelock_autolockperiod"));
        m_popupModel->setObjectName(AutomaticTimeoutModel);
        int timeout = m_settings.value(ConfigurationsStr::AutomaticTimeout, -1).toInt();
        int maximum = qMax(m_settings.value(ProvisioningStr::MaxInactivityTimeDeviceLock).toInt(), 0);
        QList<int> timeouts = m_timeouts;
        QList<int> extra = QList<int>() << maximum;
        if (timeout >= 0)
            extra.append(timeout);
        foreach (int value, extra) {
            if (value >= 0 && !timeouts.contains(value)) {
                // "off" comes first, the rest is sorted
                QList<int>::iterator it = timeouts.begin();
                QList<int>::iterator end = timeouts.end();
                while (it != end && *it == INT_MAX)
                    ++it;
                timeouts.insert(qLowerBound(it, end, value), value);
            }
        }
        foreach (int value, timeouts) {
            if (value <= maximum) {
                if (timeout >= 0 && value == timeout)
                    current = values.size();
                values.append(value);
                if (value == 0)
                    texts.append(qtTrId("qtn_devicelock_noautolock"));
                else if (value == INT_MAX)
                    texts.append(qtTrId("qtn_devicelock_autolockoff"));
                else
                    texts.append(qtTrId("qtn_devicelock_afterxminutes").arg(value));
            }
        }
    } else if (type == FailedAttemptPopup) {
        m_popup->setObjectName(FailedAttemptsList);
        m_popup->setTitle(qtTrId("qtn_devicelock_code_max_attempts"));
        m_popupModel->setObjectName(FailedAttemptModel);
        uint attempts = m_settings.value(ConfigurationsStr::AllowedFailedAttempts, 0).toUInt();
        uint maximum = m_settings.value(ProvisioningStr::MaxDevicePasswordFailedAttempts).toUInt();
        MLocale locale;
        foreach (uint value, m_attempts) {
            if (value <= maximum) {
                if (attempts > 0 && attempts == value)
                    current = values.size();
                values.append(value);
                if (value == UINT_MAX)
                    texts.append(qtTrId("qtn_devicelock_nolimit"));
                else
                    texts.append(locale.formatNumber((int)value));
            }
        }
        if (texts.isEmpty() && attempts > 0 && attempts <= maximum) {
            current = values.size();
            texts.append(locale.formatNumber((int)attempts));
            values.append(attempts);
        }
    } else if (type == WipeTypePopup) {
        m_popup->setObjectName(WipeTypeList);
        m_popup->setTitle(qtTrId("qtn_devicelock_wipe_method"));
        m_popupModel->setObjectName(WipeTypeModel);
        int wipeType = m_settings.value(ConfigurationsStr::EraseDeviceType, 0).toInt();
        int minimum = m_settings.value(ProvisioningStr::MinimalDeviceWipeTypeRequired, 0).toInt();
        foreach (int value, m_wipeTypes) {
            if (value >= minimum) {
                if (wipeType >= 0 && wipeType == value)
                    current = values.size();
                values.append(value);
                if (value == DeviceLockEnums::CleanDeviceWipe)
                    texts.append(qtTrId("qtn_devicelock_quick_erase"));
                else if (value == DeviceLockEnums::FullSecureWipe)
                    texts.append(qtTrId("qtn_devicelock_secure_erase"));
            }
        }
    } else if (type == PhoneSelectorPopup) {
        m_popup->setObjectName(PhoneSelectorList);
        m_popup->setTitle(qtTrId("qtn_comm_popup_default"));
        m_popupModel->setObjectName(PhoneSelectorModel);
        const QString &number = m_settings.value(ConfigurationsStr::TrustedContactNumber).toString();
        foreach (const QString &phone, m_phoneNumbers) {
            if (phone == number)
                current = texts.size();
            texts.append(m_locale.toLocalizedNumbers(phone));
            values.append(values.size());
        }
    }

    m_popupValues = values;
    m_popupModel->setStringList(texts);
    if (current >= 0)
        m_popup->setCurrentIndex(m_popupModel->index(current));
    m_popup->appear(MSceneWindow::DestroyWhenDone);
}

MContainer *SettingsWidget::createRecoveryContainer()
{
    MContainer *container = createContainer(this, ContainerStyle, true);
    container->setObjectName(QLatin1String("RecoveryContainer"));

    m_contactItem = new DrillDownItem(DrillDownItem::ComboBoxIcon, true);
    m_contactItem->setVisible(true);
    m_contactItem->setObjectName(QLatin1String("TrustedContact"));
    connect(m_contactItem, SIGNAL(clicked()), this, SLOT(changeTrustedContact()));

    QGraphicsLinearLayout *layout = new QGraphicsLinearLayout(Qt::Vertical, container->centralWidget());
    layout->setSpacing(0);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addItem(m_contactItem);
    return container;
}

void SettingsWidget::popupSelectionMade(const QModelIndex &index)
{
    if (m_popup)
        m_popup->setVisible(false);

    if (m_popupModel->objectName() == TrustedContactModel) {
        if (index.row() == 0)
            requestChangeSetting(ConfigurationsStr::TrustedContact, QDBusVariant(QString()));
        else
            ContactsGui::openContactPicker(this, SLOT(contactPicked(QList<QContactId>)), true,
                                           ContactsPickerFilter::FilterFlag2);
    } else if (m_popupModel->objectName() == AutomaticTimeoutModel) {
        if (index.row() < m_popupValues.size())
            requestChangeSetting(ConfigurationsStr::AutomaticTimeout,
                                 QDBusVariant((int)m_popupValues.at(index.row())));
    } else if (m_popupModel->objectName() == FailedAttemptModel) {
        if (index.row() < m_popupValues.size())
            requestChangeSetting(ConfigurationsStr::AllowedFailedAttempts,
                                 QDBusVariant((uint)m_popupValues.at(index.row())));
        else
            requestChangeSetting(ConfigurationsStr::AllowedFailedAttempts, QDBusVariant(m_attempts.at(0)));
    } else if (m_popupModel->objectName() == WipeTypeModel) {
        if (index.row() < m_popupValues.size()) {
            int wipeType = m_popupValues.at(index.row());
            requestChangeSetting(ConfigurationsStr::EraseDeviceType, QDBusVariant(wipeType));
        }
    } else if (m_popupModel->objectName() == PhoneSelectorModel) {
        if (index.row() < m_phoneNumbers.size())
            requestChangeTrustedPerson(m_contactName, m_phoneNumbers[index.row()]);
        m_phoneNumbers.clear();
        m_contactName.clear();
    }
    m_popupValues.clear();
}

MWidgetController *SettingsWidget::createSpacer(const QString &styleName)
{
    MWidgetController *spacer = new MWidgetController();
    spacer->setViewType(QLatin1String("background"));
    if (!styleName.isEmpty())
        spacer->setStyleName(styleName);
    else
        spacer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    return spacer;
}

void SettingsWidget::settingsChanged(const QVariantHash &settings)
{
    m_settings.clear();
    m_settings = settings;
    retranslateUi();
}

void SettingsWidget::contactPicked(const QList<QContactId> &contacts)
{
    if (contacts.isEmpty())
        return;

    m_phoneNumbers.clear();
    m_contactName.clear();

    QContactManager manager;
    QContact contact = manager.contact(contacts.first().localId());
    QContactName name = contact.detail<QContactName>();
    QString fullName = QString(QLatin1String("%1 %2")).arg(name.firstName()).arg(name.lastName());
    QStringList numbers;
    foreach (QContactPhoneNumber number, contact.details<QContactPhoneNumber>())
        numbers.append(number.number());

    if (numbers.size() == 1) {
        requestChangeTrustedPerson(fullName, numbers.first());
    } else if (numbers.size() > 1) {
        m_phoneNumbers = numbers;
        m_contactName = fullName;
        createPopupList(PhoneSelectorPopup);
    }
}

// NONMATCHING: registers in the inlined QSet insert, bisim says equal
void SettingsWidget::requestChangeSetting(const QString &name, const QDBusVariant &value,
                                          bool waitReply, bool cancelRequest)
{
    if (!m_deviceLock)
        return;

    MWindow *window = MApplication::instance()->activeWindow();
    WId windowId = 0;
    if (!cancelRequest) {
        windowId = window ? window->effectiveWinId() : 0;
        if (windowId) {
            connect(window, SIGNAL(destroyed(QObject *)), this, SLOT(stopRequestChangeSetting()));
            m_windowIds.insert(windowId);
        }
    } else if (!m_windowIds.isEmpty()) {
        windowId = *m_windowIds.constBegin();
        m_windowIds.remove(windowId);
    }

    QDBusPendingReply<bool> reply = m_deviceLock->changeSetting(name, value, windowId);
    if (waitReply)
        reply.waitForFinished();
}

void SettingsWidget::setPasswordPromptFinished(int result)
{
    m_promptVisible = false;
#ifndef NON_MATCHING
    // the box has the buttons Yes and No, so this is never true
    if (result == M::OkButton)
#else
    if (result == M::YesButton)
#endif
        requestChangeSetting(PasswordStr::NewPassword, QDBusVariant(QString()));
}
