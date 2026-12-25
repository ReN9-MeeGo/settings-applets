#ifndef NETWORKCELLWIDGET_H
#define NETWORKCELLWIDGET_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include "settingsitem.h"

class QGraphicsItem;

class NetworkCellWidget : public SettingsItem    // sizeof 0x44
{
    Q_OBJECT

public:
    explicit NetworkCellWidget(QGraphicsItem *);
    virtual ~NetworkCellWidget();
    virtual void retranslateUi();

private slots:
    void switchStateChanged(bool);
    void setSwitchState(bool state);

private:
    // members: see notes
};

#endif
