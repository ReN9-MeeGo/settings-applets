#ifndef DIVIDERHEADER_H
#define DIVIDERHEADER_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include "connduicommon_export.h"
#include <MWidgetController>
#include <QString>

class MLabel;
class QGraphicsItem;

namespace ConnUi {

class CONNDUICOMMON_EXPORT DividerHeader : public MWidgetController    // sizeof 0x20
{
    Q_OBJECT

public:
    DividerHeader(QString, QGraphicsItem *);
    virtual ~DividerHeader() {}

public:
    void setLabel(MLabel *);
    void label();    // ?

private:
    // members: see notes
};

}

#endif
