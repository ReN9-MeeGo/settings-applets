#include "certificatedetailsdialog.h"
#include "certificatedetailswidget.h"
#include "certificateitem.h"
#include "certificatepages.h"
#include <QGraphicsLinearLayout>

void CertificateDetailsDialog::certificateSelected(const QModelIndex &mi)
{
    CertificateItem *ci = mi.data(CertificateItemRole).value<CertificateItem *>();
    m_widget->setCertificate(ci);
}

CertificateDetailsDialog::CertificateDetailsDialog(unsigned int depth, QGraphicsWidget *parent)
    : DcpStylableWidget(parent),
      m_depth(depth)
{
    m_widget = new CertificateDetailsWidget(0);
    connect(m_widget, SIGNAL(certificateSelected(CertificateItem*)),
            this, SLOT(certificateSelected(CertificateItem*)));
    m_layout = new QGraphicsLinearLayout(Qt::Vertical);
    m_layout->addItem(m_widget);
    setLayout(m_layout);
}

CertificateDetailsDialog::~CertificateDetailsDialog()
{
}

bool CertificateDetailsDialog::back()
{
    emit detailsDone();
    return true;
}

void CertificateDetailsDialog::certificateSelected(CertificateItem *ci)
{
    emit certificateItemSelected(ci);
    emit changeWidget(IssuerDetailsPage + m_depth);
}

void CertificateDetailsDialog::certificateDeleted()
{
    emit changeWidget(MainPage);
}
