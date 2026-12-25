#ifndef OPERATORITEM_H
#define OPERATORITEM_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <MListItem>
#include <QString>

class QGraphicsItem;
class QGraphicsLayoutItem;

class OperatorItem : public MListItem    // sizeof 0x30
{
    Q_OBJECT
    Q_PROPERTY(QString title READ title WRITE setTitle)
    Q_PROPERTY(QString iconId READ iconId WRITE setIconId)

public:
    explicit OperatorItem(QGraphicsItem *);
    virtual ~OperatorItem();

public slots:
    void setSpinner(const bool &on);
    void showSpinner();
    void showIcon();

public:
    void setIconId(const QString &);
    void setTitle(const QString &);
    void createLayout();    // ?
    void titleWidget();    // ?
    void iconWidget();    // ?
    QString title();
    QString iconId();
    void removeFromLayout(QGraphicsLayoutItem *);    // ?

private:
    // members: see notes
};

#endif
