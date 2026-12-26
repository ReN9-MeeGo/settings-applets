#ifndef INTERNETADDRESSEDITORWIDGET_H
#define INTERNETADDRESSEDITORWIDGET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QString>
#include "simpleframe.h"

namespace ConnUi {

class InternetAccessPoint;

class InternetAddressEditorWidgetPrivate
{

public:
    void createPropertyEditorManager();    // ?
    void createAddressEditor(const QString &, const QString &);    // ?

private:
    // members: see notes
};

class InternetAddressEditorWidget : public SimpleFrame
{
    Q_OBJECT

public:
    explicit InternetAddressEditorWidget(const InternetAccessPoint &);
    virtual ~InternetAddressEditorWidget();

protected slots:
    void propertyChanged(const QString &property);
    void refreshLayout();

public:
    bool isValid() const;
    QMap<QString, QVariant> properties() const;

private:
    InternetAddressEditorWidgetPrivate *d_ptr;
};

}

#endif
