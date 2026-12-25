#ifndef INFOWIDGET_H
#define INFOWIDGET_H

#include <MLabel>

// sizeof 0x1c (operator new)
class InfoWidget : public MLabel
{
    Q_OBJECT

public:
    explicit InfoWidget(QGraphicsItem *parent = 0) :
        MLabel(parent)
    {
        init();
    }

    explicit InfoWidget(const QString &text, QGraphicsItem *parent = 0) :
        MLabel(parent)
    {
        init();
        setText(text);
    }

private:
    void init()
    {
        setStyleName("CommonBodyTextInverted");
        setAlignment(Qt::AlignLeft);
        setWordWrap(true);
        setWrapMode(QTextOption::WordWrap);
    }
};

#endif
