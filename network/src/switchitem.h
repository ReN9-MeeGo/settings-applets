#ifndef SWITCHITEM_H
#define SWITCHITEM_H

#include <MWidgetController>
#include <QPointer>
#include <QString>

class MButton;
class MHelpButton;
class MLabel;
class QGraphicsGridLayout;
class QGraphicsItem;

// title and subtitle with a switch and an optional help button
class SwitchItem : public MWidgetController    // sizeof 0x30
{
    Q_OBJECT

public:
    explicit SwitchItem(QGraphicsItem *parent);
    virtual ~SwitchItem() {}

    void setTitle(const QString &title);
    void setSubtitle(const QString &subtitle);
    void setHelpPageID(const QString &pageId);
    void showButtons();
    MButton *button() const;

private:
    QPointer<MLabel> m_title;             // 0x1c
    QPointer<MLabel> m_subtitle;          // 0x20
    QPointer<MButton> m_button;           // 0x24
    QPointer<MHelpButton> m_helpButton;   // 0x28
    QGraphicsGridLayout *m_layout;        // 0x2c
};

#endif
