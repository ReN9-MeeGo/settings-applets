#ifndef SIMPLECHECKBOXLABEL_H
#define SIMPLECHECKBOXLABEL_H

// PR1.3 has two functions more than the header of the SDK.

#include <MButton>
#include <MWidgetController>
#include "connduicommon_export.h"

namespace ConnUi {

class SimpleCheckBoxLabelPrivate;

class CONNDUICOMMON_EXPORT SimpleCheckBoxLabel : public MWidgetController    // sizeof 0x20
{
    Q_OBJECT

public:
    SimpleCheckBoxLabel(MButton *button, const QString &label, MTheme::ViewType buttonType = MButton::switchType,
                        QGraphicsItem *parent = 0);
    virtual ~SimpleCheckBoxLabel();

    void setHelpPageId(QString pageId);
    void setInfoText(const QString &text);
    void setShowProgressIndicator(bool show);

private:
    Q_DISABLE_COPY(SimpleCheckBoxLabel)
    SimpleCheckBoxLabelPrivate *d_ptr;    // 0x1c
};

}

#endif
