#ifndef DEVMODEMAIN_H
#define DEVMODEMAIN_H

#include <DcpWidget>

class DevModeWidget;
class MLabel;

//! Page "Developer mode": header and DevModeWidget.
class DevModeMain : public DcpWidget    // sizeof 0x2c
{
    Q_OBJECT

public:
    explicit DevModeMain(QGraphicsWidget *parent = 0);
    virtual ~DevModeMain();
    virtual void retranslateUi();

private:
    void initMain();

    DevModeWidget *widget;  // 0x20
    MWidget *unused;        // 0x24, never set
    MLabel *header;         // 0x28
};

#endif
