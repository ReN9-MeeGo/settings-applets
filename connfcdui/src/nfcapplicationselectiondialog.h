#ifndef NFCAPPLICATIONSELECTIONDIALOG_H
#define NFCAPPLICATIONSELECTIONDIALOG_H

#include <MDialog>
#include <QString>
#include <QStringList>

namespace ConnUi {

class NfcApplicationSelectionDialogPrivate;

class NfcApplicationSelectionDialog : public MDialog    // sizeof 0x20
{
    Q_OBJECT
    Q_PROPERTY(QString selectedApplication READ selectedApplication)

public:
    NfcApplicationSelectionDialog(const QStringList &, int);
    virtual ~NfcApplicationSelectionDialog();

public slots:
    virtual void done(int result);

public:
    QString selectedApplication() const;

private:
    NfcApplicationSelectionDialogPrivate *d_ptr;    // 0x1c
};

}

#endif
