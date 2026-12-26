#include "nfcsharingpermissiondialog.h"
#include "thumbnailer.h"
#include <contactexporter.h>
#include <mimetyperesolver.h>
#include <MImageWidget>
#include <MLabel>
#include <MLayout>
#include <MLinearLayoutPolicy>
#include <QFileInfo>
#include <QImage>
#include <QPixmap>
#include <QTemporaryFile>

namespace ConnUi {

NfcSharingPermissionDialog::NfcSharingPermissionDialog(const QStringList &resources)
    : MMessageBox("", M::YesButton | M::NoButton),
      d_ptr(new NfcSharingPermissionDialogPrivate)
{
    d_ptr->resources = resources;
    createContent();
}

void NfcSharingPermissionDialog::createContent()
{
    MWidget *widget = new MWidget;
    MLayout *layout = new MLayout;
    MLinearLayoutPolicy *policy = new MLinearLayoutPolicy(layout, Qt::Vertical);
    QString text;
    QString resource = d_ptr->resources[0];

    if (d_ptr->resources.count() > 1) {
        d_ptr->image = new MImageWidget("icon-m-content-nfc-inverse");
        text = qtTrId("qtn_nfc_share_multi").arg(d_ptr->resources.count());
    } else if (resource.startsWith("contact:")) {
        QFile *file = ContactExporter::createContactCardFile(resource);
        QString firstName;
        QString lastName;
        QFileInfo info(*file);
        ContactExporter::resolveContactInfo(info, firstName, lastName);
        text = qtTrId("qtn_nfc_share_contact").arg(firstName).arg(lastName);
        QImage avatar;
        if (ContactExporter::resolveContactAvatar(resource, avatar)) {
            d_ptr->image = new MImageWidget;
            d_ptr->image->setImage(avatar);
        } else {
            qWarning("Avatar picture not found for %s", resource.toAscii().constData());
        }
        delete file;
    } else {
        QFileInfo info(resource);
        text = qtTrId("qtn_nfc_share_img").arg(info.fileName());
        QUrl url(resource);
        QString mimeType = MimeTypeResolver::mimeTypeForFilePath(url.path());
        if (mimeType.startsWith("image", Qt::CaseInsensitive) || mimeType.startsWith("video", Qt::CaseInsensitive)) {
            d_ptr->thumbnailer = new Thumbnails::Thumbnailer(QUrl(), QPixmap());
            connect(d_ptr->thumbnailer, SIGNAL(thumbnail(QUrl, QUrl, QPixmap, QString)),
                    this, SLOT(thumbnail(QUrl, QUrl)));
            QList<QUrl> uris;
            QStringList mimeTypes;
            uris.append(url);
            mimeTypes.append(mimeType);
            d_ptr->image = new MImageWidget;
            d_ptr->thumbnailer->request(uris, mimeTypes, false, QString());
        }
    }

    if (d_ptr->image) {
        d_ptr->image->setStyleName("CommonThumbnail");
        policy->addItem(d_ptr->image, Qt::AlignCenter);
    }
    MWidgetController *spacer = new MWidgetController;
    spacer->setStyleName("CommonXLargeSpacer");
    policy->addItem(spacer);

    MLabel *titleLabel = new MLabel(qtTrId("qtn_nfc_share_tit"));
    titleLabel->setStyleName("CommonQueryTitle");
    titleLabel->setAlignment(Qt::AlignCenter);
    policy->addItem(titleLabel);

    MLabel *textLabel = new MLabel(text);
    textLabel->setWordWrap(true);
    textLabel->setWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);
    textLabel->setAlignment(Qt::AlignCenter);
    textLabel->setStyleName("CommonQueryText");
    policy->addItem(textLabel);

    widget->setLayout(layout);
    setCentralWidget(widget);
}

void NfcSharingPermissionDialog::thumbnail(QUrl uri, QUrl thumbnailUri)
{
    Q_UNUSED(uri);
    QImage picture(thumbnailUri.toLocalFile());
    d_ptr->image->setImage(picture);
}

NfcSharingPermissionDialog::~NfcSharingPermissionDialog()
{
    delete d_ptr;
}

NfcSharingPermissionDialogPrivate::~NfcSharingPermissionDialogPrivate()
{
    delete thumbnailer;
}

NfcSharingPermissionDialogPrivate::NfcSharingPermissionDialogPrivate()
    : thumbnailer(0),
      image(0)
{
}

}
