#ifndef CONNECTIONLISTITEM_H
#define CONNECTIONLISTITEM_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MListItem>
#include <QString>

class QGraphicsItem;

namespace ConnUi {

class ConnectionListItem;

class ConnectionListItemPrivate    // sizeof 0x20
{

public:
    explicit ConnectionListItemPrivate(ConnectionListItem *);

public:
    void createLayout(const QString &);    // ?

private:
    // members: see notes
};

class ConnectionListItem : public MListItem    // sizeof 0x20
{
    Q_OBJECT

public:
    explicit ConnectionListItem(QGraphicsItem *);
    ConnectionListItem(const QString &, QGraphicsItem *);
    virtual ~ConnectionListItem();

public:
    void setTypeImageName(const QString &);
    void setSecurityImageName(const QString &);
    void setLabel(const QString &);

private:
    // members: see notes
};

}

#endif
