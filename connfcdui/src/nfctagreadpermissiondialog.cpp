#include "nfctagreadpermissiondialog.h"
#include "nfcapplicationselectiondialog.h"
#include <contactexporter.h>
#include <contentaction/contentaction.h>
#include <urindefrecord.h>
#include <mbuttonmodel.h>
#include <MDesktopEntry>
#include <MImageWidget>
#include <MLabel>
#include <MLayout>
#include <MLinearLayoutPolicy>
#include <QFileInfo>
#include <QPixmap>
#include <QUrl>

namespace ConnUi {

class NfcTagReadPermissionDialogPrivate : public QObject    // sizeof 0x24
{
    Q_OBJECT

public:
    explicit NfcTagReadPermissionDialogPrivate(NfcTagReadPermissionDialog *dialog);
    virtual ~NfcTagReadPermissionDialogPrivate();
    void createContent(const QString &title, const QString &text, const QString &details);
    bool getApplicationInfo(const QString &application, QString &name, QString &icon) const;
    void addLeftToRightMark(QString &text);

public slots:
    void applicationSelectionFinished(int result);

public:
    NfcTagReadPermissionDialog *q_ptr;    // 0x8
    QStringList unused;                   // 0xc
    MImageWidget *image;                  // 0x10
    MWidgetController *spacer;            // 0x14
    QStringList applications;             // 0x18
    QString selectedApplication;          // 0x1c
    bool changeButtonAdded;               // 0x20
    bool directAction;                    // 0x21
};

NfcTagReadPermissionDialog::NfcTagReadPermissionDialog(const QString &mimeType, const QFileInfo &file)
    : MMessageBox("", M::YesButton | M::NoButton),
      d_ptr(new NfcTagReadPermissionDialogPrivate(this))
{
    createContent(mimeType, file);
}

void NfcTagReadPermissionDialog::createContent(const QString &mimeType, const QFileInfo &file)
{
    NfcTagReadPermissionDialogPrivate *d = d_ptr;
    button(M::YesButton)->setText(qtTrId("qtn_nfc_tags_view"));
    button(M::NoButton)->setText(qtTrId("qtn_nfc_tags_discard"));

    QString title;
    QString text;
    if (mimeType.startsWith("text/x-vcard", Qt::CaseInsensitive)
            || mimeType.startsWith("text/directory", Qt::CaseInsensitive)) {
        QString firstName;
        QString lastName;
        ContactExporter::resolveContactInfo(file, firstName, lastName);
        title = qtTrId("qtn_nfc_tags_contact_tit");
        text = QString("%1 %2").arg(firstName).arg(lastName).trimmed();
        d->image = new MImageWidget("icon-m-content-avatar-placeholder-inverse");
    } else {
        QUrl url = QUrl::fromLocalFile(file.absoluteFilePath());
        ContentAction::Action action = ContentAction::Action::defaultActionForFile(url, mimeType);
        if (!action.isValid()) {
            action = ContentAction::Action::defaultActionForFile(url);
        }
        if (action.isValid()) {
            createContent(QStringList() << action.name());
        } else {
            createContent(QStringList() << QString());
        }
        return;
    }
    d->createContent(title, text, QString());
}

NfcTagReadPermissionDialog::NfcTagReadPermissionDialog(const QString &uri, const QString &content)
    : MMessageBox("", M::YesButton | M::NoButton),
      d_ptr(new NfcTagReadPermissionDialogPrivate(this))
{
    createContent(uri, content);
}

void NfcTagReadPermissionDialog::createContent(const QString &uri, const QString &content)
{
    NfcTagReadPermissionDialogPrivate *d = d_ptr;
    button(M::YesButton)->setText(qtTrId("qtn_nfc_tags_view"));
    button(M::NoButton)->setText(qtTrId("qtn_nfc_tags_discard"));

    bool store = uri.startsWith("ovistore:link", Qt::CaseInsensitive)
            || uri.startsWith("nokia.com:ovistore:link", Qt::CaseInsensitive);
    if (!store) {
        ContentAction::Action action = ContentAction::Action::defaultActionForString(content);
        if (action.isValid()) {
            createContent(QStringList() << action.name());
        } else {
            createContent(QStringList() << QString());
        }
    } else {
        QString title = qtTrId("qtn_nfc_tags_store_tit");
        d->image = new MImageWidget("icon-m-content-ovi-store-inverse");
        d->spacer = new MWidgetController;
        d->spacer->setStyleName("CommonXLargeSpacer");
        d->createContent(title, QString(), QString());
    }
}

NfcTagReadPermissionDialog::NfcTagReadPermissionDialog(const URINDEFRecord *record, const QString &name)
    : MMessageBox("", M::YesButton | M::NoButton),
      d_ptr(new NfcTagReadPermissionDialogPrivate(this))
{
    createContent(record, name);
}

void NfcTagReadPermissionDialog::createContent(const URINDEFRecord *record, const QString &name)
{
    NfcTagReadPermissionDialogPrivate *d = d_ptr;
    button(M::YesButton)->setText(qtTrId("qtn_nfc_tags_view"));
    button(M::NoButton)->setText(qtTrId("qtn_nfc_tags_discard"));

    QString details = name;
    QString text;
    QString title;
    QString uri;
    if (record) {
        uri = QString::fromUtf8(record->getURI());
        if (!uri.contains(":")) {
            uri = "http://" + uri;
        }
    }

    if (uri.startsWith("http")) {
        title = qtTrId("qtn_nfc_tags_url_tit");
        text = uri;
        d->image = new MImageWidget("icon-m-content-url-inverse");
    } else if (uri.startsWith("tel:") || uri.startsWith("callto:")) {
        title = qtTrId("qtn_nfc_tags_contact_tit");
        text = uri;
        uri.startsWith("tel:") ? text.remove("tel:") : text.remove("callto:");
        d->addLeftToRightMark(text);
        d->image = new MImageWidget("icon-m-content-avatar-placeholder-inverse");
        button(M::YesButton)->setText(qtTrId("qtn_comm_call"));
        addButton(qtTrId("qtn_nfc_tags_view"), M::ApplyRole);
        d->directAction = true;
    } else if (uri.startsWith("sms:")) {
        title = qtTrId("qtn_nfc_tags_sms_tit");
        QUrl url(QUrl::fromPercentEncoding(uri.toUtf8()));
        QString body = url.queryItemValue("body");
        QString receiver = url.path();
        d->addLeftToRightMark(receiver);
        text = qtTrId("qtn_nfc_tags_sms_receiver").arg(receiver);
        if (!body.isEmpty()) {
            text += "\n" + body;
        }
        d->image = new MImageWidget("icon-m-content-sms-inverse");
        button(M::YesButton)->setText(qtTrId("qtn_comm_send"));
        addButton(qtTrId("qtn_nfc_tags_view"), M::ApplyRole);
        d->directAction = true;
    } else {
        ContentAction::Action action = ContentAction::Action::defaultActionForScheme(uri);
        if (action.isValid()) {
            createContent(QStringList() << action.name());
        } else {
            createContent(QStringList() << QString());
        }
        return;
    }
    d->createContent(title, details, text);
}

NfcTagReadPermissionDialog::NfcTagReadPermissionDialog(const QStringList &applications, const QString &selected)
    : MMessageBox("", M::YesButton | M::NoButton),
      d_ptr(new NfcTagReadPermissionDialogPrivate(this))
{
    d_ptr->selectedApplication = selected;
    createContent(applications);
}

void NfcTagReadPermissionDialog::createContent(const QStringList &applications)
{
    NfcTagReadPermissionDialogPrivate *d = d_ptr;
    button(M::YesButton)->setText(qtTrId("qtn_nfc_tags_view"));
    button(M::NoButton)->setText(qtTrId("qtn_nfc_tags_discard"));

    QString text;
    QString icon = "icon-m-content-nfc-inverse";
    d->applications = applications;
    if (d->selectedApplication.isEmpty() || !d->applications.contains(d->selectedApplication)) {
        d->selectedApplication = d->applications[0];
    }
    if (d->applications.count() > 1 && !d->changeButtonAdded) {
        addButton(qtTrId("qtn_nfc_tags_change_app_open"));
        d->changeButtonAdded = true;
    }
    if (d->getApplicationInfo(d->selectedApplication, text, icon)) {
        text = qtTrId("qtn_nfc_tags_app_txt").arg(text);
        button(M::YesButton)->setText(qtTrId("qtn_nfc_tags_open"));
    }
    d->image = new MImageWidget;
    if (QFileInfo(icon).isRelative()) {
        d->image->setImage(icon);
    } else {
        d->image->setPixmap(QPixmap(icon));
    }
    d->createContent(qtTrId("qtn_nfc_tags_gen_tit"), text, QString());
}

bool NfcTagReadPermissionDialogPrivate::getApplicationInfo(const QString &application, QString &name,
                                                           QString &icon) const
{
    QString fileName = QString("/usr/share/applications/%1.desktop").arg(application);
    if (!QFileInfo(fileName).exists()) {
        qWarning("NfcTagReadPermissionDialog: No desktop file provided for application %s",
                 application.toUtf8().constData());
        return false;
    }
    MDesktopEntry entry(fileName);
    if (entry.name().isEmpty() || entry.icon().isEmpty()) {
        return false;
    }
    name = entry.name().split(QChar(0x9c))[0];
    icon = entry.icon();
    return true;
}

NfcTagReadPermissionDialog::NfcTagReadPermissionDialog(const QString &text)
    : MMessageBox("", M::YesButton | M::NoButton),
      d_ptr(new NfcTagReadPermissionDialogPrivate(this))
{
    createContent(text);
}

void NfcTagReadPermissionDialog::createContent(const QString &text)
{
    NfcTagReadPermissionDialogPrivate *d = d_ptr;
    button(M::YesButton)->setText(qtTrId("qtn_nfc_tags_view"));
    button(M::NoButton)->setText(qtTrId("qtn_nfc_tags_discard"));

    QString title = qtTrId("qtn_nfc_tags_text_tit");
    QString emptyText;
    QString details;
    foreach (QChar c, text) {
        ushort code = c.unicode();
        if (code > 31 || code == '\r' || code == '\n') {
            details.append(c);
        }
    }
    d->image = new MImageWidget("icon-m-content-note-inverse");
    d->createContent(title, emptyText, details);
}

void NfcTagReadPermissionDialogPrivate::createContent(const QString &title, const QString &text,
                                                      const QString &details)
{
    NfcTagReadPermissionDialog *q = q_ptr;
    MWidget *widget = new MWidget;
    MLayout *layout = new MLayout;
    MLinearLayoutPolicy *policy = new MLinearLayoutPolicy(layout, Qt::Vertical);

    if (image) {
        image->setStyleName("CommonQueryIcon");
        policy->addItem(image, Qt::AlignCenter);
    }
    MLabel *titleLabel = new MLabel(title);
    titleLabel->setStyleName("CommonQueryTitle");
    titleLabel->setAlignment(Qt::AlignCenter);
    policy->addItem(titleLabel);

    bool hasText = !text.trimmed().isEmpty();
    if (hasText) {
        MLabel *textLabel = new MLabel(text);
        textLabel->setWordWrap(true);
        textLabel->setWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);
        textLabel->setAlignment(Qt::AlignCenter);
        textLabel->setStyleName("CommonQueryText");
        policy->addItem(textLabel);
    }
    if (!details.isEmpty()) {
        MLabel *detailsLabel = new MLabel(details);
        detailsLabel->setWordWrap(true);
        detailsLabel->setWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);
        detailsLabel->setAlignment(Qt::AlignCenter);
        if (hasText) {
            detailsLabel->setStyleName("CommonSubTitleInverted");
        } else {
            detailsLabel->setStyleName("CommonQueryText");
        }
        policy->addItem(detailsLabel);
    }
    if (spacer) {
        policy->addItem(spacer);
    }
    widget->setLayout(layout);
    q->setCentralWidget(widget);
}

void NfcTagReadPermissionDialogPrivate::applicationSelectionFinished(int result)
{
    NfcTagReadPermissionDialog *q = q_ptr;
    NfcApplicationSelectionDialog *dialog = qobject_cast<NfcApplicationSelectionDialog *>(sender());
    if (!dialog) {
        qWarning("NfcTagReadPermissionDialog: Unable cast to NfcApplicationSelectionDialog");
        return;
    }
    if (result == M::OkButton) {
        QString application = dialog->selectedApplication();
        if (!application.isEmpty()) {
            selectedApplication = application;
        }
        q->applicationSelected();
    }
}

NfcTagReadPermissionDialogPrivate::~NfcTagReadPermissionDialogPrivate()
{
}

NfcTagReadPermissionDialogPrivate::NfcTagReadPermissionDialogPrivate(NfcTagReadPermissionDialog *dialog)
    : q_ptr(dialog),
      image(0),
      spacer(0),
      changeButtonAdded(false),
      directAction(false)
{
}

void NfcTagReadPermissionDialogPrivate::addLeftToRightMark(QString &text)
{
    text.prepend(QChar(0x202a));
    text.append(QChar(0x202c));
}

NfcTagReadPermissionDialog::~NfcTagReadPermissionDialog()
{
    delete d_ptr;
}

void NfcTagReadPermissionDialog::done(int result)
{
    NfcTagReadPermissionDialogPrivate *d = d_ptr;
    MButtonModel *clicked = clickedButton();
    if (clicked) {
        if (clicked->role() == M::InvalidRole) {
            NfcApplicationSelectionDialog *dialog = new NfcApplicationSelectionDialog(
                    d->applications, d->applications.indexOf(d->selectedApplication));
            connect(dialog, SIGNAL(finished(int)), d, SLOT(applicationSelectionFinished(int)));
            dialog->appear(MSceneWindow::DestroyWhenDone);
            return;
        } else if (clicked->role() == M::ApplyRole) {
            d->directAction = false;
        }
    }
    MDialog::done(result);
}

void NfcTagReadPermissionDialog::applicationSelected()
{
    MDialog::done(M::OkButton);
}

bool NfcTagReadPermissionDialog::isDirectActionSelected() const
{
    return d_ptr->directAction;
}

QString NfcTagReadPermissionDialog::selectedApplication() const
{
    return d_ptr->selectedApplication;
}

}

#include "nfctagreadpermissiondialog.moc"
