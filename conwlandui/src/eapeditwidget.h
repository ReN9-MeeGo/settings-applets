#ifndef EAPEDITWIDGET_H
#define EAPEDITWIDGET_H

#include <QString>
#include "simpleframe.h"

class MWidget;

namespace ConnUi {

class PropertyEditorManager;

class EapEditWidgetPrivate;

class EapEditWidget : public SimpleFrame
{
    Q_OBJECT

public:
    EapEditWidget(PropertyEditorManager *, MWidget *);
    virtual ~EapEditWidget();

private slots:
    void propertyChanged(const QString &property);

public:
    void initWidget();

private:
    EapEditWidgetPrivate *d_ptr;
};

}

#endif
