#ifndef CONNECTIONLISTITEM_H
#define CONNECTIONLISTITEM_H

#include <MListItem>
#include <QString>

class QGraphicsItem;

namespace ConnUi {

class ConnectionListItemPrivate;

class ConnectionListItem : public MListItem    // sizeof 0x20
{
    Q_OBJECT

public:
    explicit ConnectionListItem(QGraphicsItem *parent = 0);
    ConnectionListItem(const QString &, QGraphicsItem *);
    virtual ~ConnectionListItem();

public:
    void setTypeImageName(const QString &);
    void setSecurityImageName(const QString &);
    void setLabel(const QString &);

private:
    ConnectionListItemPrivate *d_ptr;
};

}

#endif
