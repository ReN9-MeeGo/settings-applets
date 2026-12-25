#ifndef COUNTERCONTAINER_H
#define COUNTERCONTAINER_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <MContainer>
#include <QString>

class DataCounterValue;
class QGraphicsItem;
class QRect;

class CounterContainer : public MContainer    // sizeof 0x5c
{
    Q_OBJECT

public:
    enum Type { Type_0 };    // values unknown

public:
    CounterContainer(CounterContainer::Type, int, int, int, int, int, QGraphicsItem *);
    virtual ~CounterContainer();
    virtual void retranslateUi();
    virtual void setSentDataAmount(DataCounterValue &);    // ?
    virtual void setReceivedDataAmount(DataCounterValue &);    // ?
    virtual void setResetDate(const QString &);    // ?
    virtual void setWarningPeriod(const QString &);    // ?
    virtual void setWarningSwitch(bool);    // ?
    virtual void createContent();    // ?
    virtual void initLayout();    // ?
    virtual void counterWidget();    // ?
    virtual void resetWidget();    // ?
    virtual void limitWidget();    // ?

signals:
    void resetAccepted();
    void warningPeriodChanged(QString);
    void warningSwitchToggled(bool);

public slots:
    virtual bool checkValidity();
    void openResetDialog();

private slots:
    void emitWarningPeriodChanged();
    void closeVKB();
    void handleText(bool emitChange);
    void handleTextAndEmitChange();
    void inputMethodAreaChanged(const QRect &rect);

public:
    void widgetType();    // ?
    void defaultPeriod();    // ?
    void hasKey(int) const;    // ?

private:
    // members: see notes
};

#endif
