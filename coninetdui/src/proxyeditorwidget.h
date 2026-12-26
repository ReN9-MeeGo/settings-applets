#ifndef PROXYEDITORWIDGET_H
#define PROXYEDITORWIDGET_H

#include <QMap>
#include <QString>
#include <QVariant>
#include <simpleframe.h>
#include "internetaccesspoint.h"

class MLayout;
class MLinearLayoutPolicy;
class MWidget;

namespace ConnUi {

class PropertyEditorManager;

class ProxyEditorWidgetPrivate    // sizeof 0x24
{
public:
    ProxyEditorWidgetPrivate()
        : manager(0),
          proxyShown(false),
          automaticShown(true),
          layout(0),
          noProxyPolicy(0),
          manualPolicy(0),
          automaticPolicy(0)
    {
    }

    void checkProperties(QMap<QString, QVariant> &properties) const;
    void addManualProxyWidgets(const QString &protocol, const QString &label, const QString &prefix);
    MWidget *createEditorWithFrame(const QString &label, const QString &property, const QString &prefix, QVariant::Type type);
    MWidget *createSpacer() const;

    InternetAccessPoint iap;
    PropertyEditorManager *manager;    // 0xc
    // which policy is active; the first values fit none, so that refreshLayout() always sets one
    bool proxyShown;    // 0x10
    bool automaticShown;
    MLayout *layout;
    MLinearLayoutPolicy *noProxyPolicy;
    MLinearLayoutPolicy *manualPolicy;
    MLinearLayoutPolicy *automaticPolicy;    // 0x20
};

class ProxyEditorWidget : public SimpleFrame    // sizeof 0x24
{
    Q_OBJECT

public:
    explicit ProxyEditorWidget(const InternetAccessPoint &iap);
    virtual ~ProxyEditorWidget();

protected slots:
    void refreshLayout();

public:
    QMap<QString, QVariant> properties() const;

private:
    ProxyEditorWidgetPrivate *d_ptr;    // 0x20
};

}

#endif
