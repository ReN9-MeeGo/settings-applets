#ifndef SIMWIDGET_H
#define SIMWIDGET_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <DcpWidget>

class QGraphicsWidget;

class SimWidget : public DcpWidget    // sizeof 0x28
{
    Q_OBJECT

public:
    explicit SimWidget(QGraphicsWidget *);
    virtual ~SimWidget() {}
    virtual void retranslateUi();

private:
    // members: see notes
};

#endif
