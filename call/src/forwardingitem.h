#ifndef FORWARDINGITEM_H
#define FORWARDINGITEM_H

#include <MWidget>
#include <QString>

class DrillDownListItem;
class MLinearLayoutPolicy;
class QGraphicsItem;
class SettingsItem;

// a divert: the switch and, when it is on, the number
class ForwardingItem : public MWidget    // sizeof 0x30
{
    Q_OBJECT

public:
    // what the user did last; the names are guesses
    enum Action {
        NoAction = 0,
        NumberClicked = 1,
        SwitchedOn = 2,
        SwitchedOff = 3
    };

    explicit ForwardingItem(QGraphicsItem *parent = 0);
    virtual ~ForwardingItem();
    virtual void retranslateUi();

    void update(bool active, QString number);
    void setLabel(const QString &label);
    void showSpinner(bool show);
    QString numberContentItemText();
    void clearNumberContentItemText();
    bool switchState();
    void setDelay(int delay);
    int delay();
    Action lastAction();

signals:
    void widgetToggled(bool toggle);
    void numberContentItemClicked();

private slots:
    void onWidgetToggled(bool checked);
    void onNumberContentItemClicked();

private:
    void createLayout();
    void showNumberContentItem(bool show);

    DrillDownListItem *m_numberItem;    // 0x1c
    SettingsItem *m_switchItem;         // 0x20
    MLinearLayoutPolicy *m_policy;      // 0x24
    int m_delay;                        // 0x28
    Action m_lastAction;                // 0x2c
};

#endif
