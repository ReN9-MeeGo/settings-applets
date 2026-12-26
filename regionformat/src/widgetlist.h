#ifndef WIDGETLIST_H
#define WIDGETLIST_H

#include <MStylableWidget>

class MGridLayoutPolicy;
class MLayout;
class MLinearLayoutPolicy;

//! Widgets in one column in portrait and in two columns in landscape.
class WidgetList : public MStylableWidget    // sizeof 0x28
{
    Q_OBJECT

public:
    explicit WidgetList(QGraphicsWidget *parent = 0);
    virtual ~WidgetList();

    void addWidget(MWidget *widget);
    void removeWidget(MWidget *widget);
    void setLayoutMargins(qreal left, qreal top, qreal right, qreal bottom);

private:
    MLayout *layout;                        // 0x1c
    MLinearLayoutPolicy *portraitPolicy;    // 0x20
    MGridLayoutPolicy *landscapePolicy;     // 0x24
};

#endif
