#ifndef NETWORKMODEHANDLER_H
#define NETWORKMODEHANDLER_H

#include <CellularQt/NetworkRegistration>
#include <CellularQt/RadioAccess>
#include <QHash>
#include <QObject>
#include <QPointer>

using namespace Cellular;

class MComboBox;
class QGraphicsWidget;
class SettingsItem;

// The combo box of the network mode, or a plain item when the mode is forced.
class NetworkModeHandler : public QObject    // sizeof 0x20
{
    Q_OBJECT

public:
    explicit NetworkModeHandler(QObject *parent);
    virtual ~NetworkModeHandler();

    virtual void retranslateUi();
    QGraphicsWidget *modeWidget() const { return m_modeWidget; }

signals:
    void networkModeChanged();
    void closeCombo();

public slots:
    void dismissModeWidget();
    void refresh();

private slots:
    void modeValueChanged(int value);
    void modeIndexChanged(int value);
    void disableChanges(bool disable);

private:
    void refresh(Cellular::RadioAccess::Mode mode);
    bool forcedMode();
    bool forcedMode(Cellular::RadioAccess::Mode mode);

    QHash<RadioAccess::Mode, int> m_modeIndexes;    // 0x8
    RadioAccess *m_radioAccess;                     // 0xc
    NetworkRegistration *m_registration;            // 0x10
    QPointer<MComboBox> m_combo;                    // 0x14
    QPointer<SettingsItem> m_item;                  // 0x18
    QGraphicsWidget *m_modeWidget;                  // 0x1c
};

#endif
