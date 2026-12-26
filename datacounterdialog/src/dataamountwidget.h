#ifndef DATAAMOUNTWIDGET_H
#define DATAAMOUNTWIDGET_H

#include <QString>
#include "settingsitem.h"

// Sent or received megabytes.
class DataAmountWidget : public SettingsItem    // sizeof 0x48
{
    Q_OBJECT

public:
    enum DataAmountWidgetType {
        Sent = 0,
        Received = 1
    };

    DataAmountWidget(DataAmountWidget::DataAmountWidgetType type, QGraphicsItem *parent);
    virtual ~DataAmountWidget();

    void setDataAmount(const QString &megas);

protected:
    virtual void retranslateUi();

private:
    DataAmountWidget::DataAmountWidgetType m_type;    // 0x40
    QString m_amount;                                 // 0x44
};

#endif
