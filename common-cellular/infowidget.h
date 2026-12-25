#ifndef INFOWIDGET_H
#define INFOWIDGET_H

#include <MLabel>

// sizeof 0x1c (operator new)
class InfoWidget : public MLabel
{
    Q_OBJECT

public:
    explicit InfoWidget(const QString &text, QGraphicsItem *parent = 0) :
        MLabel(parent)
    {
        init(text);
    }

private:
    void init(const QString &text)
    {
        setStyleName("CommonBodyTextInverted");
        setAlignment(Qt::AlignLeft);
        setWordWrap(true);
        setWrapMode(QTextOption::WordWrap);
        setText(text);
    }
};

#endif
