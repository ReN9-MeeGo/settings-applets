#ifndef NFCSHARINGPERMISSIONDIALOG_H
#define NFCSHARINGPERMISSIONDIALOG_H

#include <MMessageBox>
#include <QStringList>
#include <QUrl>

class MImageWidget;

namespace Thumbnails {
class Thumbnailer;
}

namespace ConnUi {

class NfcSharingPermissionDialogPrivate    // sizeof 0xc
{

public:
    NfcSharingPermissionDialogPrivate();
    ~NfcSharingPermissionDialogPrivate();

    QStringList resources;                   // 0x0
    Thumbnails::Thumbnailer *thumbnailer;    // 0x4
    MImageWidget *image;                     // 0x8
};

class NfcSharingPermissionDialog : public MMessageBox
{
    Q_OBJECT

public:
    explicit NfcSharingPermissionDialog(const QStringList &);
    virtual ~NfcSharingPermissionDialog();
    virtual void createContent();

protected slots:
    void thumbnail(QUrl, QUrl);

private:
    NfcSharingPermissionDialogPrivate *d_ptr;    // 0x1c
};

}

#endif
