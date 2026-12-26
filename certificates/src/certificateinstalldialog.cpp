#include "certificateinstalldialog.h"
#include "certificatefile.h"
#include "certificatefilewidget.h"
#include "certificateitem.h"
#include "certificatepages.h"
#include <MBanner>
#include <MLocale>
#include <MMessageBox>
#include <QDateTime>
#include <QGraphicsLinearLayout>

void CertificateInstallDialog::openSettingsPage(const QModelIndexList &mil)
{
    QModelIndexList accepted;

    foreach (QModelIndex mi, mil) {
        CertificateItem *ci = mi.data(CertificateItemRole).value<CertificateItem *>();
        if (X509_get_serialNumber(ci->m_certificate)->type == V_ASN1_NEG_INTEGER) {
            MMessageBox *box = new MMessageBox(qtTrId("qtn_certman_corruptdialog_title"),
                                  qtTrId("qtn_certman_corruptdialog_text")
                                      .arg(ci->data(Qt::DisplayRole).toStringList()[0]),
                                  M::OkButton);
            box->setObjectName("certificateCorruptedDialog");
            box->exec();
            return;
        }

        int validity = ci->check_time();
        if (validity != 0) {
            MMessageBox *box;
            if (validity < 0) {
                box = new MMessageBox(qtTrId("qtn_certman_expdialog_title"),
                                      qtTrId("qtn_certman_expdialog_text")
                                          .arg(ci->data(Qt::DisplayRole).toStringList()[0]),
                                      M::YesButton | M::NoButton);
                box->setObjectName("certificateExpiredDialog");
            } else {
                QStringList dates = ci->data(ValidityRole).toStringList();
                MLocale locale;
                box = new MMessageBox(qtTrId("qtn_certman_notvaliddialog_title"),
                                      qtTrId("qtn_certman_notvaliddialog_text")
                                          .arg(ci->data(Qt::DisplayRole).toStringList()[0])
                                          .arg(locale.formatDateTime(
                                              QDateTime::fromString(dates[0], "yyyyMMddHHmmss'Z'"),
                                              MLocale::DateShort, MLocale::TimeNone)),
                                      M::YesButton | M::NoButton);
                box->setObjectName("certificateInvalidDialog");
            }
            if (box->exec() != M::YesButton)
                continue;
        }
        accepted.append(mi);
    }

    if (!accepted.isEmpty()) {
        emit installCertificates(accepted);
        emit changeWidget(SettingsPage);
    }
}

bool CertificateInstallDialog::certificateFileSelected(const QModelIndex &mi)
{
    CertificateFile *file = mi.data(CertificateItemRole).value<CertificateFile *>();
    return m_widget->setFile(file);
}

CertificateInstallDialog::CertificateInstallDialog(QGraphicsWidget *parent)
    : DcpStylableWidget(parent)
{
    m_widget = new CertificateFileWidget(0);
    connect(m_widget, SIGNAL(certificateSelected(QModelIndex)), this, SLOT(openDetailsPage(QModelIndex)));
    connect(m_widget, SIGNAL(installCertificates(QModelIndexList)),
            this, SLOT(openSettingsPage(QModelIndexList)));
    connect(m_widget, SIGNAL(operationCancelled()), this, SLOT(operationCancelled()));
    m_layout = new QGraphicsLinearLayout(Qt::Vertical);
    m_layout->addItem(m_widget);
    setLayout(m_layout);
}

CertificateInstallDialog::~CertificateInstallDialog()
{
}

void CertificateInstallDialog::openDetailsPage(const QModelIndex &mi)
{
    emit certificateSelected(mi);
    emit changeWidget(DetailsPage);
}

void CertificateInstallDialog::operationCancelled()
{
    emit closePage();
}

QModelIndex CertificateInstallDialog::index(CertificateItem *ci)
{
    return m_widget->index(ci);
}
