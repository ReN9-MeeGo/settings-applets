#ifndef DATACOUNTERWIDGET_H
#define DATACOUNTERWIDGET_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <DcpWidget>
#include <QString>
#include <QVariant>

class CounterContainer;
class DataCounterValue;
class QGraphicsWidget;

class DataCounterWidget : public DcpWidget    // sizeof 0x34
{
    Q_OBJECT

public:
    DataCounterWidget(bool, QGraphicsWidget * = 0);
    virtual ~DataCounterWidget();
    virtual void retranslateUi();
    virtual bool back();

signals:
    void checkValidity();
    void startInit();

private slots:
    void initWidget();
    void resetDataAmounts();
    void warningPeriodChanged(const QString &period);
    void warningSwitchToggled(bool state);
    void valueChanged(int key, QVariant value);

public:
    void initContainer(CounterContainer *);    // ?
    void updateWarningPeriodUi(CounterContainer *, const DataCounterValue *);    // ?
    void localDateString(const QString &);    // ?
    void currentGenericDate();    // ?
    void storage();    // ?

private:
    // members: see notes
};

#endif
