#ifndef HEADERWIDGET_H
#define HEADERWIDGET_H

#include <QGraphicsWidget>
#include <QPointer>
#include <QString>

class MLabel;
class MProgressIndicator;

// Page title with a spinner behind it.
class HeaderWidget : public QGraphicsWidget    // sizeof 0x20
{
    Q_OBJECT

public:
    explicit HeaderWidget(QGraphicsItem *parent = 0);

    void setText(const QString &text);

public slots:
    void setProgressIndicatorVisible(bool enable);

private:
    QPointer<MLabel> m_label;                  // 0x18
    QPointer<MProgressIndicator> m_spinner;    // 0x1c
};

#endif
