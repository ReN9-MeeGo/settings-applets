#ifndef NETWORKDATACONTAINER_H
#define NETWORKDATACONTAINER_H

#include <MContainer>
#include <QHash>
#include <QVariant>
#include "storageif.h"

class DrillDownListItem;
class MComboBox;
class MWidget;
class SwitchItem;

// data roaming and background connection settings
class NetworkDataContainer : public MContainer    // sizeof 0x34
{
    Q_OBJECT

public:
    explicit NetworkDataContainer(MWidget *parent);
    virtual ~NetworkDataContainer();

    virtual void retranslateUi();

signals:
    void countersButtonReleased();

private slots:
    void changeRoamingState(int index);
    void changeBGNormalState(bool state);
    void changeBGRoamingState(bool state);
    void gconfValueChanged(int key, QVariant value);

private:
    void createContent();
    void BGNormalStateChanged(bool restricted);
    void BGRoamingStateChanged(bool restricted);
    int defaultStateIndex();
    void updateBGRoamingSwitch();

    StorageIf *m_storage;                 // 0x1c
    MComboBox *m_roamingCombo;            // 0x20
    SwitchItem *m_bgNormal;               // 0x24
    SwitchItem *m_bgRoaming;              // 0x28
    DrillDownListItem *m_countersItem;    // 0x2c
    QHash<int, int> m_roamingIndexes;     // 0x30
};

#endif
