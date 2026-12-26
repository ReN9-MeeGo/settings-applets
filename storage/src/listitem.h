#ifndef LISTITEM_H
#define LISTITEM_H

#include <MListItem>

//! List item with an icon, a title and a subtitle.
class ListItem : public MListItem    // sizeof 0x20
{
    Q_OBJECT

public:
    ListItem(const QString &title, const QString &subtitle, QGraphicsItem *parent = 0);
    virtual ~ListItem();

    void setTitle(const QString &title);
    void setSubtitle(const QString &subtitle);
    //! Sets an image file, or a theme image if there is no such file
    void setImage(const QString &image);

private:
    class Private;
    Private *d;     // 0x1c
};

#endif
