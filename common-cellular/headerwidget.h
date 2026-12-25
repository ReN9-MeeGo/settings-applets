#ifndef HEADERWIDGET_H
#define HEADERWIDGET_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <QGraphicsWidget>
#include <QObject>
#include <QPointer>
#include <QString>

class QGraphicsItem;

class HeaderWidget : public QGraphicsWidget    // sizeof 0x20
{
    Q_OBJECT

public:
    explicit HeaderWidget(QGraphicsItem *);
    virtual ~HeaderWidget() {}

public slots:
    void setProgressIndicatorVisible(bool enable);

public:
    void setText(const QString &);

private:
    QPointer<QObject> member_18;    // 0x18, real type unknown
    QPointer<QObject> member_1c;    // 0x1c, real type unknown
    // members: see notes
};

#endif
