#ifndef INTERNETADDRESSEDITORWIDGET_H
#define INTERNETADDRESSEDITORWIDGET_H

#include <QMap>
#include <QString>
#include <QVariant>
#include <simpleframe.h>
#include "internetaccesspoint.h"

class MLinearLayoutPolicy;
class MWidget;

namespace ConnUi {

class PropertyEditorManager;

class InternetAddressEditorWidgetPrivate    // sizeof 0x20
{
public:
    void createPropertyEditorManager();
    MWidget *createAddressEditor(const QString &label, const QString &property);

    InternetAccessPoint iap;
    PropertyEditorManager *manager;    // 0xc
    MLinearLayoutPolicy *automaticAddressPolicy;
    MLinearLayoutPolicy *staticAddressPolicy;
    MLinearLayoutPolicy *automaticDnsPolicy;
    MLinearLayoutPolicy *manualDnsPolicy;
};

class InternetAddressEditorWidget : public SimpleFrame    // sizeof 0x24
{
    Q_OBJECT

public:
    explicit InternetAddressEditorWidget(const InternetAccessPoint &iap);
    virtual ~InternetAddressEditorWidget();

protected slots:
    void propertyChanged(const QString &property);
    void refreshLayout();

public:
    bool isValid() const;
    QMap<QString, QVariant> properties() const;

private:
    InternetAddressEditorWidgetPrivate *d_ptr;    // 0x20
};

}

#endif
