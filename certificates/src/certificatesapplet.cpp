#include "certificatesapplet.h"
#include "certificatedetailsdialog.h"
#include "certificatefilelistdialog.h"
#include "certificateinstalldialog.h"
#include "certificateitem.h"
#include "certificateitemwidget.h"
#include "certificatepages.h"
#include "certificatepassworddialog.h"
#include "certificatepurposes.h"
#include "certificatesettingsdialog.h"
#include "certificateslistwidget.h"
#include <DcpBrief>
#include <MAction>
#include <MBanner>
#include <MComboBox>
#include <MComponentData>
#include <MLibrary>
#include <MLocale>
#include <MMessageBox>
#include <MWidgetAction>
#include <MWidgetCreator>
#include <MWindow>
#include <QDBusConnection>
#include <QDBusInterface>
#include <QDBusMessage>
#include <QDBusReply>
#include <QtPlugin>
#include <aegis_certman.h>
#include <aegis_common.h>
#include <aegis_crypto.h>
#include <syslog.h>

// LINE is the line in Nokia's source.
#define LOG_ERROR(LINE, format, args...) \
    syslog(LOG_ERR, "%s(%d): ERROR %s: " format, __FILE__, LINE, __func__, ##args)

static const QString titleText("Certificates");
static const QString briefText("Certificates");

M_LIBRARY
M_REGISTER_WIDGET_NO_CREATE(CertificateItemWidget)

Q_EXPORT_PLUGIN2(certificatesapplet, CertificatesApplet)

static struct {
    const char *title;
    int type;
} certificateTypes[] = {
    { "qtn_certman_allcertificates", 0 },
    { "qtn_certman_rootcertificates", 1 },
    { "qtn_certman_usercertificates", 2 },
    { "qtn_certman_servercertificates", 3 },
    { 0, 4 }
};

// How the use of a private key is guarded: the first two are fixed passwords.
static const struct {
    const char *title;
    const char *password;
} keyPreferences[] = {
    { "qtn_certman_noaction", "autopassword1" },
    { "qtn_certman_notifyonly", "autopassword2" },
    { "qtn_certman_passwordprompt", 0 },
    { 0, 0 }
};

void CertificatesApplet::changePassword()
{
    CertificateItem *ci = m_selected.data(CertificateItemRole).value<CertificateItem *>();

    if (!ci->m_hasPrivateKey) {
        MBanner *banner = new MBanner();
        banner->setStyleName("InformationBanner");
        banner->setTitle(qtTrId("qtn_certman_issuer_none"));
        banner->appear(MSceneWindow::DestroyWhenDone);
        return;
    }

    QDBusConnection bus = QDBusConnection::systemBus();
    QDBusMessage message = QDBusMessage::createMethodCall(
        "com.nokia.certman", "/request", "com.nokia.certman", "ChangePrivateKeyPassword");
    QList<QVariant> arguments;
    arguments.append(ci->keyId());
    message.setArguments(arguments);
    QDBusReply<bool> reply = bus.call(message, QDBus::Block, 40000);
    if (!reply.isValid()) {
        LOG_ERROR(386, "dbus error: %s", reply.error().message().toUtf8().data());
        return;
    }
    if (!reply.value()) {
        LOG_ERROR(391, "changing password failed");
        return;
    }
}

DcpStylableWidget *CertificatesApplet::constructStylableWidget(int page)
{
    DcpStylableWidget *widget = 0;
    MWindow *window = MComponentData::activeWindow();

    if (window) {
        if (!window->isOrientationLocked()) {
            window->setPortraitOrientation();
            window->lockOrientation();
        }
    } else {
        LOG_ERROR(88, "no active window");
    }

    switch (page) {
    case MainPage:
        m_depth = 0;
        if (!m_mainWidget)
            m_mainWidget = new CertificatesListWidget(0);
        connect(m_mainWidget, SIGNAL(certificateSelected(QModelIndex)),
                this, SLOT(saveSelection(QModelIndex)));
        connect(m_mainWidget, SIGNAL(destroyed(QObject*)), this, SLOT(mainWidgetExited()));
        widget = m_mainWidget;
        break;
    case SettingsPage:
        m_depth = 0;
        widget = m_settingsDialog = new CertificateSettingsDialog(0);
        m_settingsDialog->setCertificates(m_settingsList);
        connect(m_settingsDialog, SIGNAL(newSettings(QStringList,int)),
                this, SLOT(settingsChanged(QStringList,int)));
        break;
    case FileListPage:
        m_depth = 0;
        widget = m_fileListDialog = new CertificateFileListDialog(0);
        connect(m_fileListDialog, SIGNAL(fileSelected(QModelIndex)), this, SLOT(saveSelection(QModelIndex)));
        break;
    case InstallPage:
        m_depth = 0;
        widget = m_installDialog = new CertificateInstallDialog(0);
        if (!m_installDialog->certificateFileSelected(m_selected))
            return 0;
        connect(m_installDialog, SIGNAL(certificateSelected(QModelIndex)),
                this, SLOT(saveSelection(QModelIndex)));
        connect(m_installDialog, SIGNAL(installCertificates(QModelIndexList)),
                this, SLOT(saveSelection(QModelIndexList)));
        break;
    default:
        foreach (QModelIndex mi, m_path)
            mi.data(CertificateItemRole).value<CertificateItem *>();
        if (!m_path.isEmpty()) {
            m_path.last().data(CertificateItemRole).value<CertificateItem *>();
            m_selected = m_path.last();
        } else {
            m_selected.data(CertificateItemRole).value<CertificateItem *>();
        }
        widget = m_detailsDialog = new CertificateDetailsDialog(m_depth, 0);
        m_detailsDialog->certificateSelected(m_selected);
        connect(m_detailsDialog, SIGNAL(certificateItemSelected(CertificateItem*)),
                this, SLOT(saveSelection(CertificateItem*)));
        connect(m_detailsDialog, SIGNAL(detailsDone()), this, SLOT(popSelection()));
        break;
    }
    m_page = page;
    return widget;
}

void CertificatesApplet::settingsChanged(QStringList purposes, int idx)
{
    QString suffix;
    QStringList added;
    QStringList removed;
    QStringList oldPurposes;

    foreach (QModelIndex mi, m_settingsList) {
        CertificateItem *ci = mi.data(CertificateItemRole).value<CertificateItem *>();
        QByteArray certificate;
        bool changed = false;

        if (ci->m_hasPrivateKey && ci->m_preference != idx) {
            ci->m_preference = idx;
            changed = true;
        }
        oldPurposes = ci->purposes();
        if (ci->m_isRoot) {
            suffix = "-ca";
            ci->m_type = 1;
        } else {
            suffix = "-user";
            ci->m_type = 2;
        }
        for (CertificatePurpose *p = certificatePurposes; p && p->name; p++) {
            if (purposes.contains(p->name))
                added.append(p->name + suffix);
            else if (!purposes.contains(p->name) && oldPurposes.contains(p->name))
                removed.append(p->name + suffix);
        }
        bool domainsChanged = !removed.isEmpty() || purposes.size() != oldPurposes.size();
        if ((domainsChanged || changed) && (!added.isEmpty() || !removed.isEmpty())) {
            if (!ci->serialize(certificate)) {
                LOG_ERROR(454, "could not serialize the certificate");
                return;
            }
            char *base64 = base64_encode((const RAWDATA_PTR)certificate.constData(), certificate.size());
            if (!base64) {
                LOG_ERROR(461, "base64 encoding failed");
                return;
            }
            QDBusConnection bus = QDBusConnection::systemBus();
            QDBusMessage message = QDBusMessage::createMethodCall(
                "com.nokia.certman", "/request", "com.nokia.certman", "InstallCertificateToDomains");
            QList<QVariant> arguments;
            arguments.append(base64);
            arguments.append(added);
            message.setArguments(arguments);
            QDBusReply<bool> reply = bus.call(message, QDBus::Block, 40000);
            if (!reply.isValid()) {
                LOG_ERROR(481, "dbus error: %s", reply.error().message().toUtf8().data());
                return;
            }
            if (!reply.value()) {
                LOG_ERROR(486, "insert failed");
                return;
            }
            if (purposes.isEmpty()) {
                connect(m_settingsDialog, SIGNAL(destroyed(void)),
                        m_detailsDialog, SLOT(certificateDeleted(void)));
                m_path.clear();
                m_mainWidget->removeCert(mi);
            } else if (oldPurposes.isEmpty()) {
                m_mainWidget->addCert(mi);
            }
            added.clear();
            removed.clear();
            aegis_crypto_free(base64);
            if (purposes.contains("common") || purposes.contains("common-ca")
                || purposes.contains("common-codesigning") || purposes.contains("common-codesigning-ca")
                || purposes.contains("server"))
                ci->m_hidden = 0;
            else
                ci->m_hidden = 1;
            ci->m_purposes = purposes;
            ci->m_installed = true;
        }
    }
}

QVector<MAction *> CertificatesApplet::viewMenuItems()
{
    MAction *action;

    switch (m_page) {
    case MainPage:
        if (m_mainMenu.isEmpty()) {
            if (!m_mainWidget)
                m_mainWidget = new CertificatesListWidget(0);
            MComboBox *comboBox = new MComboBox();
            comboBox->setObjectName("certificatesDisplayed");
            comboBox->setTitle(qtTrId("qtn_certman_certificatesdisplayed"));
            for (int i = 0; certificateTypes[i].title; i++)
                comboBox->addItem(qtTrId(certificateTypes[i].title));
            connect(comboBox, SIGNAL(currentIndexChanged(int)),
                    m_mainWidget, SLOT(selectShowCertificates(int)));
            comboBox->setCurrentIndex(0);
            MWidgetAction *comboAction = new MWidgetAction(this);
            comboAction->setWidget(comboBox);
            comboAction->setLocation(MAction::ApplicationMenuLocation);
            connect(comboBox, SIGNAL(clicked()), comboAction, SLOT(trigger()));
            m_mainMenu.append(comboAction);

            action = new MAction(qtTrId("qtn_certman_command_addcertificate"), this);
            action->setObjectName("importNew");
            action->setLocation(MAction::ApplicationMenuLocation);
            connect(action, SIGNAL(triggered()), this, SLOT(openFileListPage()));
            m_mainMenu.append(action);
        }
        return m_mainMenu;

    case SettingsPage:
    case FileListPage:
    case InstallPage:
    case RootDetailsPage:
        return QVector<MAction *>();

    default:
        if (m_keyMenu.isEmpty() || m_certificateMenu.isEmpty()) {
            m_keyMenu = QVector<MAction *>();
            m_certificateMenu = QVector<MAction *>();

            action = new MAction(qtTrId("qtn_certman_certsettings"), this);
            action->setLocation(MAction::ApplicationMenuLocation);
            action->setObjectName("certificateSettings");
            connect(action, SIGNAL(triggered()), this, SLOT(openSettingsPage()));
            m_keyMenu.append(action);
            m_certificateMenu.append(action);

            action = new MAction(qtTrId("qtn_certman_deletecertificate"), this);
            action->setLocation(MAction::ApplicationMenuLocation);
            action->setObjectName("deleteCertificate");
            connect(action, SIGNAL(triggered()), this, SLOT(deleteCertificate()));
            m_keyMenu.append(action);
            m_certificateMenu.append(action);

            action = new MAction(qtTrId("qtn_certman_changepassword"), this);
            action->setLocation(MAction::ApplicationMenuLocation);
            action->setObjectName("changePassword");
            connect(action, SIGNAL(triggered()), this, SLOT(changePassword()));
            m_keyMenu.append(action);
        }
        CertificateItem *ci = m_selected.data(CertificateItemRole).value<CertificateItem *>();
        if (!ci->m_installed)
            return QVector<MAction *>();
        if (ci->m_hasPrivateKey)
            return m_keyMenu;
        return m_certificateMenu;
    }
}

void CertificatesApplet::deleteCertificate()
{
    QDBusInterface *certman = new QDBusInterface("com.nokia.certman", "/request", "com.nokia.certman",
                                                 QDBusConnection::systemBus());
    if (!m_path.isEmpty()) {
        m_path.last().data(CertificateItemRole).value<CertificateItem *>();
        m_selected = m_path.last();
    } else {
        m_selected.data(CertificateItemRole).value<CertificateItem *>();
    }
    CertificateItem *ci = m_selected.data(CertificateItemRole).value<CertificateItem *>();
    if (!ci || ci->keyId() == "")
        return;

    QStringList purposes = ci->purposes();
    if (!m_selected.data(RemovableRole).toInt()) {
        MBanner *banner = new MBanner();
        banner->setStyleName("InformationBanner");
        banner->setTitle(qtTrId("qtn_certman_banner_rootdelete"));
        banner->setObjectName("rootDeleteInfoBanner");
        banner->appear(MSceneWindow::DestroyWhenDone);
    } else {
        MMessageBox box(qtTrId("qtn_certman_deletetitle"), ci->id_strings().join("\n"),
                        M::YesButton | M::NoButton);
        if (box.exec() == M::YesButton) {
            QDBusReply<bool> reply = certman->call("DeleteCertificateFromDomains", ci->keyId(),
                purposes.replaceInStrings(QRegExp("$"), ci->m_isRoot ? "-ca" : "-user"));
            if (!reply.isValid()) {
                LOG_ERROR(344, "dbus error: %s", reply.error().message().toUtf8().data());
            } else if (!reply.value()) {
                LOG_ERROR(349, "delete failed");
            } else {
                m_path.clear();
                m_mainWidget->removeCert(m_selected);
                m_mainWidget->gotoPage(MainPage);
                return;
            }
        }
    }
}

void CertificatesApplet::popSelection()
{
    foreach (QModelIndex mi, m_path)
        mi.data(CertificateItemRole).value<CertificateItem *>();
    if (m_depth > 0)
        m_depth--;
    if (!m_path.isEmpty())
        m_path.removeLast();
}

void CertificatesApplet::saveSelection(const QModelIndexList &mil)
{
    foreach (QModelIndex mi, mil)
        mi.data(CertificateItemRole).value<CertificateItem *>();
    m_settingsList = mil;
}

bool CertificatesApplet::preferenceChanged(CertificateItem *ci, int idx)
{
    EVP_PKEY *key;
    aegis_key_id keyId;
    QString oldPassword;
    QString newPassword;
    QByteArray buffer;

    buffer = ci->keyId().toUtf8();
    aegis_certman_str_to_key_id(buffer.data(), keyId);
    QString name = ci->data(Qt::DisplayRole).toStringList()[0];
    CertificatePasswordDialog askDialog(CertificatePasswordDialog::AskPassword, name,
                                        CertificatePasswordDialog::CertificateLabel);
    CertificatePasswordDialog newDialog(CertificatePasswordDialog::NewPassword, name,
                                        CertificatePasswordDialog::NoLabel);
    CertificatePasswordDialog changeDialog(CertificatePasswordDialog::ChangePassword, name,
                                           CertificatePasswordDialog::NoLabel);

    newPassword = keyPreferences[idx].password;

    if (ci->m_preference >= 0) {
        oldPassword = keyPreferences[ci->m_preference].password;
        for (;;) {
            if (oldPassword == 0) {
                if (newPassword == 0) {
                    if (!changeDialog.exec())
                        return false;
                    oldPassword = changeDialog.password();
                    newPassword = changeDialog.changedPassword();
                    if (newPassword.isNull())
                        continue;
                } else {
                    if (!askDialog.exec())
                        return false;
                    oldPassword = askDialog.password();
                }
            } else if (newPassword == 0) {
                if (!newDialog.exec())
                    return false;
                newPassword = newDialog.changedPassword();
                if (newPassword.isNull())
                    continue;
            }

            buffer = oldPassword.toUtf8();
            if (aegis_certman_retrieve_key(keyId, &key, buffer.data()) == 0)
                break;
            if (keyPreferences[ci->m_preference].password) {
                MBanner *banner = new MBanner();
                banner->setStyleName("InformationBanner");
                banner->setTitle("Retrieving key failed");
                banner->appear(MSceneWindow::DestroyWhenDone);
                return false;
            }
            oldPassword = keyPreferences[ci->m_preference].password;
            newPassword = keyPreferences[idx].password;
            MBanner *banner = new MBanner();
            banner->setStyleName("InformationBanner");
            banner->setTitle(qtTrId("qtn_certman_incorrectpassword"));
            banner->appear(MSceneWindow::DestroyWhenDone);
        }

        buffer = newPassword.toUtf8();
        if (aegis_certman_store_key(keyId, key, buffer.data()) != 0) {
            MBanner *banner = new MBanner();
            banner->setStyleName("InformationBanner");
            banner->setTitle("Storing key failed");
            banner->appear(MSceneWindow::DestroyWhenDone);
            EVP_PKEY_free(key);
            return false;
        }
        ci->m_preference = idx;
        EVP_PKEY_free(key);
        return true;
    }

    if (newPassword == 0) {
        if (!newDialog.exec())
            return false;
        newPassword = newDialog.changedPassword();
        if (newPassword.isNull())
            return false;
    }
    buffer = newPassword.toUtf8();
    int result = aegis_certman_store_key(keyId, ci->m_key, buffer.data());
    if (result != 0) {
        LOG_ERROR(549, "storing key failed (%d)", result);
        MBanner *banner = new MBanner();
        banner->setStyleName("InformationBanner");
        banner->setTitle("Storing key failed");
        banner->appear(MSceneWindow::DestroyWhenDone);
        return false;
    }
    ci->m_preference = idx;
    return true;
}

QString CertificatesApplet::title() const
{
    switch (m_page) {
    case MainPage:
        return qtTrId("qtn_certman_certificatemanagertitle");
    case SettingsPage:
        return qtTrId("qtn_certman_certificatesettings");
    case FileListPage:
        return qtTrId("qtn_certman_certificatepackagename").arg("");
    case InstallPage:
        return qtTrId("qtn_certman_certificatepackagename").arg("");
    default:
        return qtTrId("qtn_certman_certdetails");
    }
}

void CertificatesApplet::init()
{
    MLocale locale;
    locale.installTrCatalog("duicontrolpanel-certificatesapplet");
    MLocale::setDefault(locale);
}

void CertificatesApplet::saveSelection(CertificateItem *ci)
{
    if (m_path.isEmpty())
        m_path.append(m_selected);
    if (ci->m_installed)
        m_selected = m_mainWidget->index(ci);
    else
        m_selected = m_installDialog->index(ci);
    m_path.append(m_selected);
    m_depth++;
}

void CertificatesApplet::openSettingsPage()
{
    if (!m_settingsList.isEmpty())
        m_settingsList.clear();
    if (!m_path.isEmpty())
        m_settingsList.append(m_path.last());
    else
        m_settingsList.append(m_selected);
    m_mainWidget->gotoPage(SettingsPage);
}

CertificatesApplet::~CertificatesApplet()
{
}

CertificatesApplet::CertificatesApplet()
    : m_page(MainPage),
      m_mainWidget(0)
{
}

DcpBrief *CertificatesApplet::constructBrief(int)
{
    return new DcpBrief();
}

void CertificatesApplet::mainWidgetExited()
{
    m_page = MainPage;
    m_mainWidget = 0;
    MWindow *window = MComponentData::activeWindow();
    if (window) {
        if (window->isOrientationLocked())
            window->unlockOrientation();
    } else {
        LOG_ERROR(291, "no active window");
    }
}

void CertificatesApplet::openFileListPage()
{
    m_mainWidget->gotoPage(FileListPage);
}

void CertificatesApplet::saveSelection(const QModelIndex &mi)
{
    m_selected = mi;
}
