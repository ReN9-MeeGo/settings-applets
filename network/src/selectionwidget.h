#ifndef SELECTIONWIDGET_H
#define SELECTIONWIDGET_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <DcpWidget>

class QGraphicsWidget;

class SelectionWidget : public DcpWidget    // sizeof 0x30
{
    Q_OBJECT

public:
    explicit SelectionWidget(QGraphicsWidget *);
    virtual ~SelectionWidget();
    virtual void retranslateUi();
    virtual bool back();

private slots:
    void manualSelected();
    void automaticSelected();
    void setSpinner(bool start);

public:
    void initWidget();    // ?
    void showOperatorContainer(bool);    // ?

private:
    // members: see notes
};

#endif
