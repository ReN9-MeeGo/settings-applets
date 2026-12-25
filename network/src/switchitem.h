#ifndef SWITCHITEM_H
#define SWITCHITEM_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <MWidgetController>
#include <QObject>
#include <QPointer>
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
    QPointer<QObject> member_1c;    // 0x1c, real type unknown
    QPointer<QObject> member_20;    // 0x20, real type unknown
    QPointer<QObject> member_24;    // 0x24, real type unknown
    QPointer<QObject> member_28;    // 0x28, real type unknown
    // members: see notes
};

#endif
