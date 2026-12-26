#ifndef WLANSECURITYWIDGET_P_H
#define WLANSECURITYWIDGET_P_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>

class MWidget;

namespace ConnUi {

class WlanSecurityWidget;

class WlanSecurityWidgetPrivate : public QObject    // sizeof 0x74
{
    Q_OBJECT

public:
    explicit WlanSecurityWidgetPrivate(WlanSecurityWidget *);
    virtual ~WlanSecurityWidgetPrivate();

public slots:
    void securityModeChanged(const QString &security);
    void propertyChanged(const QString &property);
    void wapiKeyTypeChanged(int modelIndex);
    void promptPasswordChanged(bool value);

public:
    void createWapiPskWidgets();    // ?
    void createWapiCertificateWidgets();    // ?
    void createWpaPskWidgets();    // ?
    void createWpaEapWidgets();    // ?
    void wpaEapTypeChanged(const QString &);    // ?
    void createWpaEapMethodWidgets();    // ?
    void wpaEapMethodChanged(const QString &);    // ?
    void wepDefaultKeyChanged(int);    // ?
    void createWepWidgets(int);    // ?
    void createCertificateWidgets();    // ?
    void createUsernameWidgets(const QString &);    // ?
    void createPasswordWidgets(const QString &);    // ?
    void addSpacer();    // ?
    void createPromptWidgets();    // ?
    void addWidget(MWidget *);    // ?
    void filterWidgets();    // ?
    void createOpenWidgets();    // ?

private:
    // members: see notes
};

}

#endif
