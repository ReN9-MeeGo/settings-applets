#ifndef WPAEAPSHEET_P_H
#define WPAEAPSHEET_P_H

#include <QObject>
#include <QList>
#include <QPointer>
#include <QString>
#include "wlanwpaeap.h"

class MButton;
class MLinearLayoutPolicy;
class MTextEdit;
class MWidget;

namespace ConnUi {

class CertificateModel;
class PropertyEditorManager;
class SimpleFrame;
class WpaEapSheet;

class WpaEapSheetPrivate : public QObject
{
    Q_OBJECT

public:
    explicit WpaEapSheetPrivate(WpaEapSheet *q);
    virtual ~WpaEapSheetPrivate();

public slots:
    void propertyChanged(const QString &property);
    void createTypeWidgets();
    void createMethodWidgets();
    void checkCredentials();
    void promptPasswordChanged(bool value);

public:
    void addWidget(MWidget *widget);

    WpaEapSheet *q_ptr;
    PropertyEditorManager *manager;
    QList<MWidget *> widgets;    // widgets for the selected type
    CertificateModel *certificates;
    WlanWpaEap eap;
    MTextEdit *userNameEdit;
    MButton *promptPassword;
    MTextEdit *passwordEdit;
    QPointer<SimpleFrame> passwordFrame;
    MLinearLayoutPolicy *policy;
    bool passwordVisible;
};

}

#endif
