#ifndef PROXYEDITORWIDGET_H
#define PROXYEDITORWIDGET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QMap>
#include <QString>
#include <QVariant>
#include "simpleframe.h"

namespace ConnUi {

class InternetAccessPoint;

class ProxyEditorWidgetPrivate
{

public:
    void checkProperties(QMap<QString, QVariant> &) const;    // ?
    void addManualProxyWidgets(const QString &, const QString &, const QString &);    // ?
    void createEditorWithFrame(const QString &, const QString &, const QString &, QVariant::Type);    // ?
    void createSpacer() const;    // ?

private:
    // members: see notes
};

class ProxyEditorWidget : public SimpleFrame
{
    Q_OBJECT

public:
    explicit ProxyEditorWidget(const InternetAccessPoint &);
    virtual ~ProxyEditorWidget();

protected slots:
    void refreshLayout();

public:
    QMap<QString, QVariant> properties() const;

private:
    ProxyEditorWidgetPrivate *d_ptr;
};

}

#endif
