#ifndef INFOITEM_H
#define INFOITEM_H

#include <MStylableWidget>

class MLabel;

//! A title with a text below it.
class InfoItem : public MStylableWidget    // sizeof 0x2c
{
    Q_OBJECT

public:
    explicit InfoItem(const QString &name, QGraphicsWidget *parent = 0);
    virtual ~InfoItem();

    void setTitle(const QString &title);
    void setContent(const QString &content);

private:
    void *unused1;          // 0x1c
    void *unused2;          // 0x20
    MLabel *titleLabel;     // 0x24
    MLabel *contentLabel;   // 0x28
};

#endif
