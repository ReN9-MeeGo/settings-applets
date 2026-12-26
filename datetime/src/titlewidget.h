#ifndef TITLEWIDGET_H
#define TITLEWIDGET_H

#include <MLabel>

//! Title at the top of a page.
class TitleWidget : public MLabel    // sizeof 0x1c
{
public:
    explicit TitleWidget(const QString &text, const QString &style = "CommonHeaderInverted") :
        MLabel(text)
    {
        setWordWrap(true);
        setStyleName(style);
        setAlignment(Qt::AlignLeading | Qt::AlignAbsolute);
    }
};

#endif
