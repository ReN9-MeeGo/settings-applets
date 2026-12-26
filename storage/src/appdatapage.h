#ifndef APPDATAPAGE_H
#define APPDATAPAGE_H

#include "appdatalist.h"
#include <DcpWidget>

//! Page with the data size of each application.
class AppDataPage : public DcpWidget    // sizeof 0x24
{
    Q_OBJECT

public:
    explicit AppDataPage(AppDataList::Model *model, QGraphicsWidget *parent = 0);
    virtual ~AppDataPage();

private:
    class Private;
    Private *d;     // 0x20
};

#endif
