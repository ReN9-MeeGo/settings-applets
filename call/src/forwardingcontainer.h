#ifndef FORWARDINGCONTAINER_H
#define FORWARDINGCONTAINER_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MWidgetController>
#include <QContactDetail>
#include <QContactId>
#include <QList>
#include <QString>
#include "cellularaction.h"
#include "forwardingitem.h"

QTM_USE_NAMESPACE

class MWidget;

class ForwardingContainer : public MWidgetController    // sizeof 0x34
{
    Q_OBJECT

public:
    explicit ForwardingContainer(MWidget *);
    virtual ~ForwardingContainer();
    virtual void retranslateUi();

signals:
    void itemDeactivated(CellularAction::DivertType);
    void itemActivated(CellularAction::DivertType, QString, int);
    void checkConditionalDivertStates();
    void checkUnconditionalDivertState();
    void initFailed();

public slots:
    void hideConditionalItems(bool hide);
    void checkConditionalDiverts();
    void checkUnconditionalDivert();

private slots:
    void widgetToggled(bool toggle);
    void launchNumberSheet(ForwardingItem *item = 0, QString number = QString());
    void ppDone(QList<QContactId> a);
    void ppDetailDone(const QList<QContactDetail> &details);
    void ppDetailDisappear(int result);
    void sheetAccepted();
    void sheetRejected();
    void launchContentPicker();

public:
    void clearDivertNumber(CellularAction::DivertType);    // ?
    void updateUnconditionalUi();    // ?
    void handleNumberSheetInput(const QString &, ForwardingItem *, CellularAction::DivertType);    // ?
    void clearItems();    // ?
    void removeItem(CellularAction::DivertType);    // ?
    void updateItem(CellularAction::DivertType, bool, const QString &, int, bool);    // ?
    void removeDivertFromUpdateList(CellularAction::DivertType);    // ?
    void itemToggleState(CellularAction::DivertType);    // ?
    void createItems();    // ?
    void hideItem(bool, ForwardingItem *);    // ?
    void updateConditionalUi();    // ?
    void addDivertToUpdateList(CellularAction::DivertType);    // ?

private:
    // members: see notes
};

#endif
