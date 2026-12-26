#ifndef LOCATIONSETTINGSLISTITEM_H
#define LOCATIONSETTINGSLISTITEM_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MStylableWidget>
#include <QString>

class QGraphicsItem;

class LocationSettingsListItem : public MStylableWidget    // sizeof 0x30
{
    Q_OBJECT

public:
    explicit LocationSettingsListItem(QGraphicsItem *);
    virtual ~LocationSettingsListItem();
    virtual void createLayout();    // ?
    virtual void clearLayout();    // ?

public:
    void title();    // ?
    void subtitle();    // ?
    void setTitle(QString);
    void setSubtitle(QString);
    void subtitleLabelWidget();    // ?
    void titleLabelWidget();    // ?

private:
    // members: see notes
};

#endif
