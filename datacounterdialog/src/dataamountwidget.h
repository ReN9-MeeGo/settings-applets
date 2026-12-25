#ifndef DATAAMOUNTWIDGET_H
#define DATAAMOUNTWIDGET_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <QString>
#include "settingsitem.h"

class QGraphicsItem;

class DataAmountWidget : public SettingsItem    // sizeof 0x48
{
    Q_OBJECT

public:
    enum DataAmountWidgetType { DataAmountWidgetType_0 };    // values unknown

public:
    DataAmountWidget(DataAmountWidget::DataAmountWidgetType, QGraphicsItem *);
    virtual ~DataAmountWidget();
    virtual void retranslateUi();

public:
    void setDataAmount(const QString &);

private:
    // members: see notes
};

#endif
