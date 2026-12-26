#ifndef NFCSHARINGPERMISSIONDIALOG_H
#define NFCSHARINGPERMISSIONDIALOG_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MMessageBox>
#include <QStringList>
#include <QUrl>

namespace ConnUi {

class NfcSharingPermissionDialogPrivate    // sizeof 0xc
{

public:
    NfcSharingPermissionDialogPrivate();
    ~NfcSharingPermissionDialogPrivate();

private:
    // members: see notes
};

class NfcSharingPermissionDialog : public MMessageBox
{
    Q_OBJECT

public:
    explicit NfcSharingPermissionDialog(const QStringList &);
    virtual ~NfcSharingPermissionDialog();
    virtual void createContent();    // ?

protected slots:
    void thumbnail(QUrl, QUrl);

private:
    // members: see notes
};

}

#endif
