#ifndef DRILLDOWNITEM_H
#define DRILLDOWNITEM_H

#include <MListItem>
#include <QPointer>

class MImageWidget;
class MLabel;
class QGraphicsGridLayout;
class QGraphicsWidget;

// list item with a title, a subtitle and an arrow on the right
class DrillDownItem : public MListItem    // sizeof 0x38
{
public:
    enum IconType { DrillDownIcon, ComboBoxIcon };

    explicit DrillDownItem(IconType iconType, bool multiLine = false, QGraphicsItem *parent = 0);
    virtual ~DrillDownItem();

    void setTitle(const QString &title);
    void setSubtitle(const QString &subtitle);

private:
    void createLayout();
    MImageWidget *imageWidget();
    MLabel *titleLabelWidget();
    MLabel *subtitleLabelWidget();
    QGraphicsWidget *createSpacer();

    QGraphicsGridLayout *m_layout;    // 0x1c
    QPointer<MImageWidget> m_image;    // 0x20
    QPointer<MLabel> m_title;    // 0x24
    QPointer<MLabel> m_unused;    // 0x28, never set
    QPointer<MLabel> m_subtitle;    // 0x2c
    IconType m_iconType;    // 0x30
    bool m_multiLine;    // 0x34
};

#endif
