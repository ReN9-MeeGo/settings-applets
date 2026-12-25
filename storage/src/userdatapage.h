#ifndef USERDATAPAGE_H
#define USERDATAPAGE_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <DcpWidget>

class QGraphicsWidget;

class UserDataPage : public DcpWidget    // sizeof 0x24
{
    Q_OBJECT

public:
    explicit UserDataPage(QGraphicsWidget *);
    virtual ~UserDataPage();

private:
    // members: see notes
};

#endif
