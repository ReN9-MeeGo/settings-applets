#include "certificatesettingsdialog.h"
#include "certificateitem.h"
#include "certificatepurposes.h"
#include "certificatesettingswidget.h"
#include <MBanner>
#include <QGraphicsLinearLayout>

bool CertificateSettingsDialog::back()
{
    emit newSettings(m_widget->getPurposes(), m_widget->getPreference());
    return true;
}

void CertificateSettingsDialog::setCertificates(const QModelIndexList &mil)
{
    QStringList purposes;
    bool hasKey = false;
    int preference = -1;

    foreach (QModelIndex mi, mil) {
        CertificateItem *ci = mi.data(CertificateItemRole).value<CertificateItem *>();
        m_items.append(ci);
        if (purposes.isEmpty())
            purposes = ci->purposes();
        if (purposes.isEmpty()) {
            for (CertificatePurpose *p = certificatePurposes; p && p->name; p++)
                purposes << p->name;
        }
        if (!hasKey)
            hasKey = ci->m_hasPrivateKey;
        if (hasKey)
            preference = ci->m_preference;
    }
    if (hasKey)
        m_widget->purposesAndPreferenceDialog(purposes, preference);
    else
        m_widget->purposesDialog(purposes);
}

CertificateSettingsDialog::CertificateSettingsDialog(QGraphicsWidget *parent)
    : DcpStylableWidget(parent)
{
    QGraphicsLinearLayout *layout = new QGraphicsLinearLayout(Qt::Vertical);
    m_widget = new CertificateSettingsWidget(0);
    layout->addItem(m_widget);
    setLayout(layout);
}

CertificateSettingsDialog::~CertificateSettingsDialog()
{
}
