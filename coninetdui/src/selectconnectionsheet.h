#ifndef SELECTCONNECTIONSHEET_H
#define SELECTCONNECTIONSHEET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include "internetaccesspoint.h"
#include "simplesheet.h"

class QGraphicsItem;

namespace ConnUi {

class ConnectionModel;

class SelectConnectionSheet : public SimpleSheet
{
    Q_OBJECT
    M_CONTROLLER(SelectConnectionSheet)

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

class SelectConnectionSheetPrivate : public QObject
{
    Q_OBJECT

public:
    virtual ~SelectConnectionSheetPrivate();

public slots:
    void checkSelection();
    void disconnectButtonClicked();
    void changeToManualDialogFinished(int result);
    void disconnected(InternetAccessPoint iap);
    void connected(InternetAccessPoint iap);

private:
    // members: see notes
};

}

#endif
