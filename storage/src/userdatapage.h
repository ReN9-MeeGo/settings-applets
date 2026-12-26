#ifndef USERDATAPAGE_H
#define USERDATAPAGE_H

#include <DcpWidget>

//! Unfinished page for the user's data, no text of it is translated.
class UserDataPage : public DcpWidget    // sizeof 0x24
{
    Q_OBJECT

public:
    explicit UserDataPage(QGraphicsWidget *parent = 0);
    virtual ~UserDataPage();

private:
    class Private;
    Private *d;     // 0x20
};

#endif
