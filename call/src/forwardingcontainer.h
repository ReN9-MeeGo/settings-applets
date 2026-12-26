#ifndef FORWARDINGCONTAINER_H
#define FORWARDINGCONTAINER_H

#include <MWidgetController>
#include <QContactDetail>
#include <QContactId>
#include <QHash>
#include <QList>
#include <QPointer>
#include <QString>
#include "cellularaction.h"
#include "forwardingitem.h"
#include "forwardingsheet.h"

QTM_USE_NAMESPACE

class MLinearLayoutPolicy;
class MWidget;

// the four diverts of the call forwarding page
class ForwardingContainer : public MWidgetController    // sizeof 0x34
{
    Q_OBJECT

public:
    explicit ForwardingContainer(MWidget *parent = 0);
    virtual ~ForwardingContainer();
    virtual void retranslateUi();

    void createItems();
    void updateItem(CellularAction::DivertType type, bool active, const QString &number, int delay, bool keepNumber);
    void removeItem(CellularAction::DivertType type);
    void clearItems();
    void clearDivertNumber(CellularAction::DivertType type);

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

private:
    void updateUnconditionalUi();
    void updateConditionalUi();
    void handleNumberSheetInput(const QString &number, ForwardingItem *item, CellularAction::DivertType type);
    void addDivertToUpdateList(CellularAction::DivertType type);
    void removeDivertFromUpdateList(CellularAction::DivertType type);
    bool itemToggleState(CellularAction::DivertType type);
    void hideItem(bool hide, ForwardingItem *item);

    QHash<CellularAction::DivertType, ForwardingItem *> m_items;    // 0x1c
    QList<CellularAction::DivertType> m_order;                      // 0x20, the order in the layout
    QList<CellularAction::DivertType> m_updateList;                 // 0x24, wait for the network
    MLinearLayoutPolicy *m_policy;                                  // 0x28
    ForwardingItem *m_currentItem;                                  // 0x2c, not set in the constructor
    QPointer<ForwardingSheet> m_sheet;                              // 0x30
};

#endif
