#ifndef OPERATORCONTAINER_H
#define OPERATORCONTAINER_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <MWidgetController>
#include <QList>

class OperatorEntry;
class QGraphicsItem;

class OperatorContainer : public MWidgetController    // sizeof 0x2c
{
    Q_OBJECT

public:
    explicit OperatorContainer(QGraphicsItem *);
    virtual ~OperatorContainer();
    virtual void retranslateUi();

signals:
    void searchingOperators(bool);
    void selectionError(int);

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

public:
    void populateNetworkList(QList<OperatorEntry>, int);    // ?
    void setSearching(bool);
    void manualMode();    // ?

private:
    // members: see notes
};

class OperatorEntry
{

public:
    ~OperatorEntry();

private:
    // members: see notes
};

#endif
