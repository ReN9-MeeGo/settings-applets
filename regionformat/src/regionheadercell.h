#ifndef REGIONHEADERCELL_H
#define REGIONHEADERCELL_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <MBasicListItem>
#include <MLabel>
#include <MSeparator>
#include <QGraphicsLinearLayout>

class RegionHeaderCell : public MBasicListItem
{
    Q_OBJECT

public:
    virtual ~RegionHeaderCell() {}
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

private:
    // members: see notes
};

#endif
