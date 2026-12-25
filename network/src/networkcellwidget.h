#ifndef NETWORKCELLWIDGET_H
#define NETWORKCELLWIDGET_H

#include <CellularQt/NetworkCell>
#include "settingsitem.h"

using namespace Cellular;

class QGraphicsItem;

// switch for the cell info display
class NetworkCellWidget : public SettingsItem    // sizeof 0x44
{
    Q_OBJECT

public:
    explicit NetworkCellWidget(QGraphicsItem *parent);
    virtual ~NetworkCellWidget();

    virtual void retranslateUi();

private slots:
    void switchStateChanged(bool state);
    void setSwitchState(bool state);

private:
    NetworkCell *m_cell;    // 0x40
};

#endif
