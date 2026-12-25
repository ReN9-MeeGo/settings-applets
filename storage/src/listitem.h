#ifndef LISTITEM_H
#define LISTITEM_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MListItem>
#include <QString>

class QGraphicsItem;

class ListItem : public MListItem    // sizeof 0x20
{
    Q_OBJECT

public:
    ListItem(const QString &, const QString &, QGraphicsItem *);
    virtual ~ListItem();

public:
    void setTitle(const QString &);
    void setSubtitle(const QString &);
    void setImage(const QString &);

private:
    // members: see notes
};

#endif
