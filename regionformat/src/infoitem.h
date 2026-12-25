#ifndef INFOITEM_H
#define INFOITEM_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <MStylableWidget>
#include <QString>

class QGraphicsWidget;

class InfoItem : public MStylableWidget    // sizeof 0x2c
{
    Q_OBJECT

public:
    InfoItem(const QString &, QGraphicsWidget *);
    virtual ~InfoItem();

public:
    void setTitle(const QString &);
    void setContent(const QString &);

private:
    // members: see notes
};

#endif
