#ifndef FORWARDINGSHEET_H
#define FORWARDINGSHEET_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <MSheet>
#include <QString>
#include "cellularaction.h"

class ForwardingSheet : public MSheet    // sizeof 0x2c
{
    Q_OBJECT

public:
    ForwardingSheet(const QString &, CellularAction::DivertType);
    virtual ~ForwardingSheet();

signals:
    void accepted();
    void rejected();
    void launchContentPicker();

private slots:
    void numberChanged();
    void focusEdit();

public:
    void number();    // ?
    void divertType();    // ?
    void setLayout();

private:
    // members: see notes
};

#endif
