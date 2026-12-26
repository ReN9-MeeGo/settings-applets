#ifndef OPERATORITEM_H
#define OPERATORITEM_H

#include <MListItem>
#include <QString>

class MImageWidget;
class MLabel;
class MProgressIndicator;
class QGraphicsGridLayout;
class QGraphicsItem;
class QGraphicsLayoutItem;

// list item of one network operator
class OperatorItem : public MListItem    // sizeof 0x30
{
    Q_OBJECT
    Q_PROPERTY(QString title READ title WRITE setTitle)
    Q_PROPERTY(QString iconId READ iconId WRITE setIconId)

public:
    explicit OperatorItem(QGraphicsItem *parent = 0);
    virtual ~OperatorItem();

    QString title();
    void setTitle(const QString &title);
    QString iconId();
    void setIconId(const QString &iconId);

public slots:
    void setSpinner(const bool &on);
    void showSpinner();
    void showIcon();

private:
    QGraphicsGridLayout *createLayout();
    MLabel *titleWidget();
    MImageWidget *iconWidget();
    bool removeFromLayout(QGraphicsLayoutItem *item);

    QGraphicsGridLayout *m_layout;    // 0x1c
    MLabel *m_title;                  // 0x20
    MImageWidget *m_icon;             // 0x24
    MProgressIndicator *m_spinner;    // 0x28
    bool m_spinning;                  // 0x2c
};

#endif
