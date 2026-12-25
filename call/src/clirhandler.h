#ifndef CLIRHANDLER_H
#define CLIRHANDLER_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <QObject>
#include "anonymity.h"
#include "cellularaction.h"

class ClirHandler : public QObject    // sizeof 0x20
{
    Q_OBJECT

public:
    explicit ClirHandler(QObject *);
    virtual ~ClirHandler();
    virtual void retranslateUi();    // ?

signals:
    void clirChanged();

private slots:
    void clirResult(Anonymity::AnonymityMode result);
    void clirSelected(int index);

public:
    void setSearching();
    void dismissClirWidget();    // ?
    void initClirWidget(CellularIfConstants::ClirStatus, CellularIfConstants::SSError);    // ?
    void updateWidget();    // ?

private:
    // members: see notes
};

#endif
