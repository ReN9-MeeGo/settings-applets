#ifndef SELECTCONNECTIONSHEET_H
#define SELECTCONNECTIONSHEET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include "internetaccesspoint.h"
#include "simplesheet.h"

class QGraphicsItem;

namespace ConnUi {

class ConnectionModel;

class SelectConnectionSheet : public SimpleSheet
{
    Q_OBJECT

public:
    SelectConnectionSheet(ConnectionModel *, QGraphicsItem *);
    explicit SelectConnectionSheet(QGraphicsItem *);
    virtual ~SelectConnectionSheet();
    virtual void createContent();    // ?

signals:
    void internetAccessPointSelected();
    void internetAccessPointEditSelected();

protected slots:
    void showProgressIndicator();
    void hideProgressIndicator();

public:
    void selectedScanResults() const;    // ?

private:
    // members: see notes
};

}

#endif
