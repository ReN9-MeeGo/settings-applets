#ifndef APPDATAPAGE_H
#define APPDATAPAGE_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <DcpWidget>
#include "appdatalist.h"

class QGraphicsWidget;

class AppDataPage : public DcpWidget    // sizeof 0x24
{
    Q_OBJECT

public:
    AppDataPage(AppDataList::Model *, QGraphicsWidget *);
    virtual ~AppDataPage();

private:
    // members: see notes
};

#endif
