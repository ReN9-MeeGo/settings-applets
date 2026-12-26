#ifndef COUNTERCONTAINER_H
#define COUNTERCONTAINER_H

#include <MContainer>
#include <QString>
#include "datacountervalue.h"
#include "storageif.h"

class DataAmountWidget;
class MButton;
class MLabel;
class MTextEdit;
class MWidgetController;
class QRect;
class SettingsItem;

// Counters of the home or the roaming networks with the warning limit.
class CounterContainer : public MContainer    // sizeof 0x5c
{
    Q_OBJECT

public:
    enum Type {
        Home = 0,
        Roaming = 1
    };

    CounterContainer(CounterContainer::Type type, int sentKey, int receivedKey, int limitKey, int periodKey, int resetKey, QGraphicsItem *parent);
    virtual ~CounterContainer();

    virtual void setSentDataAmount(DataCounterValue &value);
    virtual void setReceivedDataAmount(DataCounterValue &value);
    virtual void setResetDate(const QString &date);
    virtual void setWarningPeriod(const QString &period);
    virtual void setWarningSwitch(bool on);

    CounterContainer::Type widgetType();
    DataCounterValue defaultPeriod();
    bool hasKey(int key) const;

    StorageKeys::KeyId sentKey() const { return StorageKeys::KeyId(m_sentKey); }
    StorageKeys::KeyId receivedKey() const { return StorageKeys::KeyId(m_receivedKey); }
    StorageKeys::KeyId limitKey() const { return StorageKeys::KeyId(m_limitKey); }
    StorageKeys::KeyId periodKey() const { return StorageKeys::KeyId(m_periodKey); }
    StorageKeys::KeyId resetKey() const { return StorageKeys::KeyId(m_resetKey); }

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

protected:
    virtual void createContent();
    virtual void initLayout();
    virtual MWidgetController *counterWidget();
    virtual MWidgetController *resetWidget();
    virtual MWidgetController *limitWidget();
    virtual void retranslateUi();

private:
    CounterContainer::Type m_type;    // 0x1c
    DataAmountWidget *m_sent;         // 0x20
    DataAmountWidget *m_received;     // 0x24
    MButton *m_resetButton;           // 0x28
    SettingsItem *m_resetItem;        // 0x2c
    MLabel *m_subTitle;               // 0x30
    SettingsItem *m_warningItem;      // 0x34
    MTextEdit *m_periodEdit;          // 0x38
    MLabel *m_periodLabel;            // 0x3c
    QString m_previousPeriod;         // 0x40
    int m_sentKey;                    // 0x44
    int m_receivedKey;                // 0x48
    int m_limitKey;                   // 0x4c, 0 when the warning is off
    int m_periodKey;                  // 0x50, the limit that the user wrote
    int m_resetKey;                   // 0x54
    int m_toolbarId;                  // 0x58
};

#endif
