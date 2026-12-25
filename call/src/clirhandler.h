#ifndef CLIRHANDLER_H
#define CLIRHANDLER_H

#include <MComboBox>
#include <QHash>
#include <QObject>
#include <QPointer>
#include "anonymity.h"
#include "cellularaction.h"
#include "settingsitem.h"

class MWidgetController;

// "send my caller id": a combo box, or an item with a spinner while the state is asked
class ClirHandler : public QObject    // sizeof 0x20
{
    Q_OBJECT

public:
    // index in the combo box; the names are guesses
    enum ClirStatus {
        Unknown = -1,
        NetworkDefault = 0,
        SendCallerId = 1,
        HideCallerId = 2
    };

    explicit ClirHandler(QObject *parent = 0);
    virtual ~ClirHandler();
    virtual void retranslateUi();

    MWidgetController *widget() const { return m_widget; }
    void setSearching();
    void dismissClirWidget();
    void initClirWidget(CellularIfConstants::ClirStatus status, CellularIfConstants::SSError error);

signals:
    void clirChanged();

private slots:
    void clirResult(Anonymity::AnonymityMode result);
    void clirSelected(int index);

private:
    void updateWidget();

    QPointer<MComboBox> m_combo;                            // 0x8
    QPointer<SettingsItem> m_item;                          // 0xc
    MWidgetController *m_widget;                            // 0x10, the one of the two to show
    Anonymity *m_anonymity;                                 // 0x14
    ClirStatus m_status;                                    // 0x18
    QHash<Anonymity::AnonymityMode, ClirStatus> m_modes;    // 0x1c
};

#endif
