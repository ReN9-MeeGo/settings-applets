#ifndef SETTINGSWIDGET_H
#define SETTINGSWIDGET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <DcpStylableWidget>
#include <QContactId>
#include <QList>
#include <QModelIndex>
#include <QString>

class MWidgetStyleContainer;
class PopupType;
class QDBusVariant;
class QVariantHash;

class SettingsWidget : public DcpStylableWidget
{
    Q_OBJECT

public:
    virtual ~SettingsWidget();
    virtual void retranslateUi();
    virtual inline  const char *styleType() const { return 0; }    // body is a guess
    virtual MWidgetStyleContainer *createStyleContainer() const { return 0; }    // body is a guess

private slots:
    void changeEraseType();
    void changeAutolockTimeout();
    void changeAllowedAttempts();
    void changeTrustedContact();
    void changePassword();
    void setPasswordPrompt();
    void setPasswordPromptFinished(int result = int());
    void createPopupList(const PopupType &type);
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
