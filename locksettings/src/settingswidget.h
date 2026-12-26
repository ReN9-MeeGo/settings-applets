#ifndef SETTINGSWIDGET_H
#define SETTINGSWIDGET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QVariant>
#include <DcpStylableWidget>
#include <QContactId>
#include <MStylableWidget>
#include <MWidgetStyle>
#include <QList>
#include <QModelIndex>
#include <QString>

QTM_USE_NAMESPACE

class QDBusVariant;

enum PopupType { PopupType_0 };    // values unknown

class SettingsWidget : public DcpStylableWidget
{
    Q_OBJECT
    M_STYLABLE_WIDGET(MWidgetStyle)

public:
    virtual ~SettingsWidget();
    virtual void retranslateUi();

private slots:
    void changeEraseType();
    void changeAutolockTimeout();
    void changeAllowedAttempts();
    void changeTrustedContact();
    void changePassword();
    void setPasswordPrompt();
    void setPasswordPromptFinished(int result = int());
    void createPopupList(PopupType type);
    void popupSelectionMade(const QModelIndex &index);
    void contactPicked(const QList<QContactId> &contacts);
    void requestChangeTrustedPerson(const QString &name, const QString &phone);
    void settingsChanged(const QVariantHash &settings);
    void requestChangeSetting(const QString &name, const QDBusVariant &value, bool waitReply = bool(), bool cancelRequest = bool());
    void stopRequestChangeSetting();

private:
    // members: see notes
};

#endif
