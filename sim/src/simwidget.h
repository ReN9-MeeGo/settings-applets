#ifndef SIMWIDGET_H
#define SIMWIDGET_H

#include <DcpWidget>

class HeaderWidget;
class QGraphicsWidget;
class SimLogic;

class SimWidget : public DcpWidget    // sizeof 0x28
{
    Q_OBJECT

public:
    explicit SimWidget(QGraphicsWidget *parent = 0);
    virtual ~SimWidget() {}

protected:
    virtual void retranslateUi();

private:
    SimLogic *m_logic;         // 0x20
    HeaderWidget *m_header;    // 0x24
};

#endif
