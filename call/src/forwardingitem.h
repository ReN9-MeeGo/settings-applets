#ifndef FORWARDINGITEM_H
#define FORWARDINGITEM_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <MWidget>
#include <QString>

class QGraphicsItem;

class ForwardingItem : public MWidget    // sizeof 0x30
{
    Q_OBJECT

public:
    explicit ForwardingItem(QGraphicsItem *);
    virtual ~ForwardingItem();
    virtual void retranslateUi();

signals:
    void widgetToggled(bool toggle);
    void numberContentItemClicked();

private slots:
    void onWidgetToggled(bool checked);
    void onNumberContentItemClicked();

public:
    void createLayout();    // ?
    void update(bool, QString);    // ?
    void setLabel(const QString &);
    void showSpinner(bool);    // ?
    void showNumberContentItem(bool);    // ?
    void numberContentItemText();    // ?
    void clearNumberContentItemText();    // ?
    void switchState();    // ?
    void setDelay(int);
    void delay();    // ?
    void lastAction();    // ?

private:
    // members: see notes
};

#endif
