#ifndef DIVIDERHEADER_H
#define DIVIDERHEADER_H

#include "connduicommon_export.h"
#include <MWidgetController>
#include <QString>

class MLabel;
class QGraphicsItem;

namespace ConnUi {

class DividerHeaderPrivate;

class CONNDUICOMMON_EXPORT DividerHeader : public MWidgetController    // sizeof 0x20
{
    Q_OBJECT

public:
    DividerHeader(QString title, QGraphicsItem *parent = 0);
    virtual ~DividerHeader() {}

    void setLabel(MLabel *label);
    MLabel *label();

private:
    DividerHeaderPrivate *d_ptr;    // 0x1c
};

}

#endif
