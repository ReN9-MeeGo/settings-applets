#ifndef WIDGETLIST_H
#define WIDGETLIST_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <MStylableWidget>

class MWidget;
class QGraphicsWidget;

class WidgetList : public MStylableWidget    // sizeof 0x28
{
    Q_OBJECT

public:
    explicit WidgetList(QGraphicsWidget *);
    virtual ~WidgetList();

public:
    void addWidget(MWidget *);    // ?
    void removeWidget(MWidget *);    // ?
    void setLayoutMargins(float, float, float, float);

private:
    // members: see notes
};

#endif
