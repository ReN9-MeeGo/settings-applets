#ifndef REGIONHEADERCELL_H
#define REGIONHEADERCELL_H

#include <MBasicListItem>
#include <MLabel>
#include <MSeparator>
#include <QGraphicsLinearLayout>

//! Header of a group in the list.
class RegionHeaderCell : public MBasicListItem    // sizeof 0x20
{
    Q_OBJECT

public:
    RegionHeaderCell() :
        MBasicListItem(MBasicListItem::SingleTitle)
    {
        init();
    }

    void init()
    {
        titleLabelWidget()->setContentsMargins(0, 0, 0, 0);
        titleLabelWidget()->setStyleName("CommonGroupHeaderInverted");
        setStyleName("CommonGroupHeaderPanelInverted");
    }

protected:
    virtual QGraphicsLayout *createLayout()
    {
        QGraphicsLinearLayout *layout = new QGraphicsLinearLayout(Qt::Horizontal, this);
        layout->setContentsMargins(0, 0, 0, 0);
        layout->setSpacing(0);
        MSeparator *separator = new MSeparator(0, Qt::Horizontal);
        separator->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        separator->setContentsMargins(0, 0, 0, 0);
        separator->setStyleName("CommonGroupHeaderDividerInverted");
        layout->addItem(separator);
        layout->addItem(titleLabelWidget());
        return layout;
    }
};

#endif
