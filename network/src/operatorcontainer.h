#ifndef OPERATORCONTAINER_H
#define OPERATORCONTAINER_H

#include <CellularQt/NetworkRegistration>
#include <MWidgetController>
#include <QList>
#include "operatorlist.h"

using namespace Cellular;

class QGraphicsItem;

// search for operators and manual selection of one
class OperatorContainer : public MWidgetController    // sizeof 0x2c
{
    Q_OBJECT

public:
    explicit OperatorContainer(QGraphicsItem *parent);
    virtual ~OperatorContainer();

    virtual void retranslateUi();

signals:
    void searchingOperators(bool searching);
    void selectionError(int code);

public slots:
    void manualSelectionActivated();
    void automaticSelectionActivated();
    void reset();

private slots:
    void availableOperatorsSuccess();
    void availableOperatorsFailed();
    void availableOperatorsCanceled();
    void selectOperator(int index);
    void selectOperatorSuccess();
    void selectOperatorFailed();
    void selectOperatorCanceled();

private:
    void populateNetworkList(QList<OperatorEntry> operators, int selected);
    void setSearching(bool searching);
    bool manualMode();

    NetworkRegistration *m_registration;    // 0x1c
    OperatorList *m_operatorList;           // 0x20
    bool m_searching;                       // 0x24, not set by the constructor
    bool m_showCurrent;                     // 0x25
    int m_selected;                         // 0x28
};

#endif
