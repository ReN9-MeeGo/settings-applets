#ifndef SWITCHITEM_H
#define SWITCHITEM_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <MWidgetController>
#include <QString>

class QGraphicsItem;

class SwitchItem : public MWidgetController    // sizeof 0x30
{
    Q_OBJECT

public:
    explicit SwitchItem(QGraphicsItem *);
    virtual ~SwitchItem() {}

public:
    void setTitle(const QString &);
    void setSubtitle(const QString &);
    void setHelpPageID(const QString &);
    void showButtons();    // ?
    void button() const;    // ?

private:
    // members: see notes
};

#endif
