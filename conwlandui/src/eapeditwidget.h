#ifndef EAPEDITWIDGET_H
#define EAPEDITWIDGET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QString>
#include "simpleframe.h"

class MWidget;

namespace ConnUi {

class PropertyEditorManager;

class EapEditWidget : public SimpleFrame
{
    Q_OBJECT

public:
    EapEditWidget(PropertyEditorManager *, MWidget *);
    virtual ~EapEditWidget();

private slots:
    void propertyChanged(const QString &property);

public:
    void initWidget();    // ?

private:
    // members: see notes
};

}

#endif
