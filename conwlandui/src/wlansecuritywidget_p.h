#ifndef WLANSECURITYWIDGET_P_H
#define WLANSECURITYWIDGET_P_H

#include <QObject>
#include <QList>
#include <QPointer>
#include <QString>
#include "wlanwpaeap.h"

class MComboBox;
class MLayout;
class MLinearLayoutPolicy;
class MWidget;
class MWidgetController;
class QAbstractItemModel;

namespace ConnUi {

class PropertyEditorManager;
class PskPropertyMapper;
class SimpleFrame;
class WapiCertificateModel;
class WapiPresharedKeyTextEdit;
class WapiPskPropertyMapper;
class WlanSecurityWidget;

class WlanSecurityWidgetPrivate : public QObject    // sizeof 0x74
{
    Q_OBJECT

public:
    explicit WlanSecurityWidgetPrivate(WlanSecurityWidget *q);
    virtual ~WlanSecurityWidgetPrivate();

public slots:
    void securityModeChanged(const QString &security);
    void propertyChanged(const QString &property);
    void wapiKeyTypeChanged(int modelIndex);
    void promptPasswordChanged(bool value);

public:
    void createWapiPskWidgets();
    void createWapiCertificateWidgets();
    void createWpaPskWidgets();
    void createWpaEapWidgets();
    void wpaEapTypeChanged(const QString &type);
    void createWpaEapMethodWidgets();
    void wpaEapMethodChanged(const QString &method);
    void wepDefaultKeyChanged(int index);
    void createWepWidgets(int index);
    void createCertificateWidgets();
    void createUsernameWidgets(const QString &property);
    void createPasswordWidgets(const QString &property);
    MWidgetController *addSpacer();
    void createPromptWidgets();
    void addWidget(MWidget *widget);
    void filterWidgets();
    void createOpenWidgets();

    WlanSecurityWidget *q_ptr;
    PropertyEditorManager *manager;
    MLayout *layout;    // 0x10
    MLinearLayoutPolicy *listPolicy;    // for the modes with many widgets
    MLinearLayoutPolicy *singlePolicy;    // for the modes with one key
    MComboBox *securityCombo;    // 0x1c
    MComboBox *eapTypeCombo;
    MComboBox *eapMethodCombo;
    MComboBox *certificateCombo;
    QPointer<QAbstractItemModel> infrastructureModel;    // 0x2c
    QPointer<QAbstractItemModel> adhocModel;
    QList<MWidget *> widgets;    // widgets for the selected mode
    QList<MWidget *> keptWidgets;    // those filterWidgets() does not remove
    QString security;    // 0x3c
    QString eapType;
    QString eapMethod;
    WlanWpaEap eap;    // 0x48
    PskPropertyMapper *pskMapper;
    WapiPskPropertyMapper *wapiPskMapper;
    WapiPresharedKeyTextEdit *wapiKeyEdit;
    QPointer<SimpleFrame> passwordFrame;    // 0x5c
    bool passwordVisible;
    MComboBox *rootCertificateCombo;
    WapiCertificateModel *rootCertificates;
    MComboBox *userCertificateCombo;
    WapiCertificateModel *userCertificates;    // 0x70
};

}

#endif
