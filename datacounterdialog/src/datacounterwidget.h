#ifndef DATACOUNTERWIDGET_H
#define DATACOUNTERWIDGET_H

#include <DcpWidget>
#include <QHash>
#include <QString>
#include <QVariant>

class CallTimersContainer;
class CounterContainer;
class DataCounterValue;
class MLabel;
class MLinearLayoutPolicy;
class StorageIf;

// Page with the call timers and the data counters.
class DataCounterWidget : public DcpWidget    // sizeof 0x34
{
    Q_OBJECT

public:
    DataCounterWidget(bool showTitle, QGraphicsWidget *parent = 0);
    virtual ~DataCounterWidget();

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

protected:
    virtual void retranslateUi();

private:
    void initContainer(CounterContainer *container);
    void updateWarningPeriodUi(CounterContainer *container, const DataCounterValue *limit);
    QString localDateString(const QString &date);
    QString currentGenericDate();
    StorageIf *storage();

    MLinearLayoutPolicy *m_policy;                 // 0x20
    CallTimersContainer *m_callTimers;             // 0x24
    QHash<int, CounterContainer *> m_containers;   // 0x28, by CounterContainer::Type
    StorageIf *m_storage;                          // 0x2c
    MLabel *m_title;                               // 0x30
};

#endif
