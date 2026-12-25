#ifndef SELECTIONWIDGET_H
#define SELECTIONWIDGET_H

#include <DcpWidget>

class HeaderWidget;
class MLinearLayoutPolicy;
class OperatorContainer;
class QGraphicsWidget;
class SelectionModeWidget;

// page for the network operator selection
class SelectionWidget : public DcpWidget    // sizeof 0x30
{
    Q_OBJECT

public:
    explicit SelectionWidget(QGraphicsWidget *parent = 0);
    virtual ~SelectionWidget();

    virtual void retranslateUi();
    virtual bool back();

private slots:
    void manualSelected();
    void automaticSelected();
    void setSpinner(bool start);

private:
    void initWidget();
    void showOperatorContainer(bool show);

    MLinearLayoutPolicy *m_policy;               // 0x20
    SelectionModeWidget *m_modeWidget;           // 0x24
    OperatorContainer *m_operatorContainer;      // 0x28
    HeaderWidget *m_header;                      // 0x2c
};

#endif
