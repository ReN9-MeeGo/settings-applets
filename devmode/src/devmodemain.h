#ifndef DEVMODEMAIN_H
#define DEVMODEMAIN_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <DcpWidget>

class QGraphicsWidget;

class DevModeMain : public DcpWidget    // sizeof 0x2c
{
    Q_OBJECT

public:
    explicit DevModeMain(QGraphicsWidget *);
    virtual ~DevModeMain();
    virtual void retranslateUi();

public:
    void initMain();    // ?

private:
    // members: see notes
};

#endif
