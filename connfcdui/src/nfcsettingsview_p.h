#ifndef NFCSETTINGSVIEW_P_H
#define NFCSETTINGSVIEW_P_H

#include <QObject>
#include <QString>

class MButton;
class QTimer;

namespace ConnUi {

class NfcAdapter;
class NfcSettingsView;
class OfflineMode;
class SimpleCheckBoxLabel;

class NfcSettingsViewPrivate : public QObject    // sizeof 0x24
{
    Q_OBJECT

public:
    NfcSettingsViewPrivate(NfcAdapter *, NfcSettingsView *);
    virtual ~NfcSettingsViewPrivate();

public slots:
    void updatePoweredStatus();
    void adapterPropertyChanged(const QString &property);
    void onOffToggled(bool checked);
    void offlineQueryfinished(int result);
    void confirmationToggled(bool checked);
    void statusTimeout();
    void showStartFailQueryDialog();

public:
    NfcSettingsView *q_ptr;                // 0x8
    NfcAdapter *adapter;                   // 0xc
    MButton *button;                       // 0x10
    QTimer *timer;                         // 0x14
    bool powerRequested;                   // 0x18
    OfflineMode *offlineMode;              // 0x1c
    SimpleCheckBoxLabel *checkBoxLabel;    // 0x20
};

}

#endif
