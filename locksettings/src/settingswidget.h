#ifndef SETTINGSWIDGET_H
#define SETTINGSWIDGET_H

#include <DcpStylableWidget>
#include <MLocale>
#include <MWidgetStyle>
#include <QContactId>
#include <QHash>
#include <QList>
#include <QModelIndex>
#include <QPointer>
#include <QSet>
#include <QString>
#include <QStringList>
#include <QVariant>
#include <devicelockif.h>

QTM_USE_NAMESPACE

class DrillDownItem;
class MContainer;
class MLabel;
class MPopupList;
class QDBusVariant;
class QStringListModel;
class RemotePluginInterface;

enum PopupType {
    TrustedContactPopup,
    AutomaticTimeoutPopup,
    FailedAttemptPopup,
    WipeTypePopup,
    PhoneSelectorPopup
};

class SettingsWidget : public DcpStylableWidget    // sizeof 0x7c
{
    Q_OBJECT

public:
    explicit SettingsWidget(const QList<RemotePluginInterface *> &plugins, QGraphicsWidget *parent = 0);
    virtual ~SettingsWidget();
    virtual void retranslateUi();
    // M_STYLABLE_WIDGET without the registration of the style
    virtual const char *styleType() const { return "MWidgetStyle"; }

protected:
    virtual MWidgetStyleContainer *createStyleContainer() const { return new MWidgetStyleContainer(); }

private slots:
    void changeEraseType();
    void changeAutolockTimeout();
    void changeAllowedAttempts();
    void changeTrustedContact();
    void changePassword();
    void setPasswordPrompt();
    void setPasswordPromptFinished(int result = 0);
    void createPopupList(PopupType type);
    void popupSelectionMade(const QModelIndex &index);
    void contactPicked(const QList<QContactId> &contacts);
    void requestChangeTrustedPerson(const QString &name, const QString &phone);
    void settingsChanged(const QVariantHash &settings);
    void requestChangeSetting(const QString &name, const QDBusVariant &value,
                              bool waitReply = false, bool cancelRequest = false);
    void stopRequestChangeSetting();

private:
    void createContents(const QList<RemotePluginInterface *> &plugins);
    MContainer *createRemoteContainer(const QList<RemotePluginInterface *> &plugins);
    QString localizedContact(const QString &contact);
    MContainer *createOptionsContainer();
    MContainer *createRecoveryContainer();
    MWidgetController *createSpacer(const QString &styleName);

    MLocale m_locale;    // 0x20
    QPointer<DrillDownItem> m_timeoutItem;    // 0x2c
    QPointer<DrillDownItem> m_passwordItem;    // 0x30
    QPointer<DrillDownItem> m_attemptsItem;    // 0x34
    QPointer<DrillDownItem> m_contactItem;    // 0x38
    QPointer<MPopupList> m_popup;    // 0x3c
    QPointer<QStringListModel> m_popupModel;    // 0x40
    QList<qint64> m_popupValues;    // 0x44, of the rows of the popup
    QList<int> m_timeouts;    // 0x48
    QList<uint> m_attempts;    // 0x4c
    QList<int> m_wipeTypes;    // 0x50
    QStringList m_phoneNumbers;    // 0x54
    QString m_contactName;    // 0x58
    QPointer<MLabel> m_header;    // 0x5c
    QPointer<MContainer> m_optionsContainer;    // 0x60
    QPointer<MContainer> m_recoveryContainer;    // 0x64
    QPointer<MContainer> m_remoteContainer;    // 0x68
    QPointer<DeviceLock::DeviceLockIf> m_deviceLock;    // 0x6c
    QVariantHash m_settings;    // 0x70
    QSet<uint> m_windowIds;        // 0x74, windows with a request in progress
    bool m_promptVisible;    // 0x78
};

#endif
