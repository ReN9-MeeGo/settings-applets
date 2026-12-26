#ifndef LOCATIONSETTINGSLISTITEM_H
#define LOCATIONSETTINGSLISTITEM_H

#include <MStylableWidget>
#include <QString>

class MLabel;
class MLayout;
class MLinearLayoutPolicy;
class QGraphicsItem;

// Not used by the applet itself.
class LocationSettingsListItem : public MStylableWidget    // sizeof 0x30
{
    Q_OBJECT

public:
    explicit LocationSettingsListItem(QGraphicsItem *parent = 0);
    virtual ~LocationSettingsListItem();

    virtual void createLayout();
    virtual void clearLayout();

    QString title();
    QString subtitle();
    void setTitle(QString title);
    void setSubtitle(QString subtitle);
    MLabel *subtitleLabelWidget();
    MLabel *titleLabelWidget();

private:
    MLabel *m_titleLabel;                     // 0x1c
    MLabel *m_subtitleLabel;                  // 0x20
    MLayout *m_layout;                        // 0x24
    MLinearLayoutPolicy *m_portraitPolicy;   // 0x28
    MLinearLayoutPolicy *m_landscapePolicy;    // 0x2c
};

#endif
