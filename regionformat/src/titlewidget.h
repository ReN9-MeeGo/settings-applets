#ifndef TITLEWIDGET_H
#define TITLEWIDGET_H

#include <MLabel>
#include <MStylableWidget>
#include <QGraphicsLinearLayout>

//! Header of a page.
class TitleWidget : public MStylableWidget    // sizeof 0x20
{
public:
    explicit TitleWidget(const QString &title, QGraphicsItem *parent = 0) :
        MStylableWidget(parent)
    {
        QGraphicsLinearLayout *layout = new QGraphicsLinearLayout(Qt::Vertical);
        layout->setContentsMargins(0, 0, 0, 0);
        layout->setSpacing(0);
        setLayout(layout);
        label = new MLabel(title);
        label->setStyleName("CommonHeaderInverted");
        layout->addItem(label);
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    }

    void setTitle(const QString &title) { label->setText(title); }

private:
    MLabel *label;      // 0x1c
};

#endif
