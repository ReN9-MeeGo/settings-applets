#ifndef NFCSETTINGSVIEW_P_H
#define NFCSETTINGSVIEW_P_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>

namespace ConnUi {

class NfcAdapter;
class NfcSettingsView;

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

private:
    // members: see notes
};

}

#endif
