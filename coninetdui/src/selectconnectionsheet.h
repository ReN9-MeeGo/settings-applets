#ifndef SELECTCONNECTIONSHEET_H
#define SELECTCONNECTIONSHEET_H

#include "internetaccesspoint.h"
#include "simplesheet.h"

class QGraphicsItem;

namespace ConnUi {

class ConnectionModel;
class ScanResult;
class SelectConnectionSheetPrivate;

class SelectConnectionSheet : public SimpleSheet
{
    Q_OBJECT

public:
    SelectConnectionSheet(ConnectionModel *, QGraphicsItem *);
    explicit SelectConnectionSheet(QGraphicsItem *);
    virtual ~SelectConnectionSheet();
    virtual void createContent();

signals:
    void internetAccessPointSelected();
    void internetAccessPointEditSelected();

protected slots:
    void showProgressIndicator();
    void hideProgressIndicator();

public:
    QList<ScanResult> selectedScanResults() const;

private:
    ConnectionModel *model() const;

    SelectConnectionSheetPrivate *d_ptr;
};

}

#endif
