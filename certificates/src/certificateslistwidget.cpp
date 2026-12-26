#include "certificateslistwidget.h"
#include "certificateitem.h"
#include "certificatepages.h"
#include "certificatesfiltermodel.h"
#include "certificateslist.h"
#include "certificatesmodel.h"
#include <MLabel>
#include <MLayout>
#include <MLinearLayoutPolicy>
#include <MProgressIndicator>
#include <MSeparator>
#include <QItemSelectionModel>
#include <syslog.h>

static const struct {
    const char *title;
    int type;
} certificateTypes[] = {
    { "qtn_certman_allcertificates", 0 },
    { "qtn_certman_rootcertificates", 1 },
    { "qtn_certman_usercertificates", 2 },
    { "qtn_certman_servercertificates", 3 },
    { 0, 4 }
};

QModelIndex CertificatesListWidget::index(CertificateItem *ci)
{
    QModelIndexList found = m_model->match(m_model->index(0), KeyIdRole, ci->data(KeyIdRole));
    if (found.isEmpty()) {
        syslog(LOG_ERR, "%s(%d): ERROR %s: %s not found in model", __FILE__, 214, __func__,
               ci->data(Qt::DisplayRole).toStringList().join(" ").toUtf8().data());
        return QModelIndex();
    }
    return found[0];
}

CertificatesListWidget::CertificatesListWidget(QGraphicsWidget *parent)
    : DcpStylableWidget(parent),
      m_layout(0),
      m_spinnerPolicy(0),
      m_listPolicy(0),
      m_emptyPolicy(0),
      m_title(0),
      m_unused(0),
      m_model(0),
      m_list(0),
      m_type(4),
      m_spinner(0)
{
    initWidget();
}

void CertificatesListWidget::initWidget()
{
    m_layout = new MLayout();
    m_layout->setContentsMargins(0, 0, 0, 0);
    m_layout->setPolicy(spinnerPolicy(m_layout));
    setLayout(m_layout);
    connect(listWidget(), SIGNAL(itemClicked(QModelIndex)), this, SLOT(listItemSelected(QModelIndex)));
}

MLinearLayoutPolicy *CertificatesListWidget::spinnerPolicy(MLayout *layout)
{
    if (!m_spinnerPolicy) {
        m_spinnerPolicy = new MLinearLayoutPolicy(layout, Qt::Vertical);
        m_spinnerPolicy->addItem(titleLabelWidget());
        m_spinnerPolicy->addItem(separatorWidget("CommonHeaderDividerInverted"));
        m_spinnerPolicy->addStretch();
        m_spinnerPolicy->addItem(spinnerWidget());
        m_spinnerPolicy->setAlignment(spinnerWidget(), Qt::AlignCenter);
        m_spinnerPolicy->addStretch();
    }
    return m_spinnerPolicy;
}

MProgressIndicator *CertificatesListWidget::spinnerWidget()
{
    if (!m_spinner) {
        m_spinner = new MProgressIndicator(this, MProgressIndicator::spinnerType);
        m_spinner->setUnknownDuration(true);
        m_spinner->setObjectName("certListSpinner");
        m_spinner->setStyleName("CommonLargeSpinnerInverted");
    }
    return m_spinner;
}

void CertificatesListWidget::addCert(QModelIndex mi)
{
    m_model->populate(mi.data(CertificateItemRole).value<CertificateItem *>());
    m_filter->invalidate();
    if (!m_filter->rowCount())
        m_layout->setPolicy(emptyPolicy(m_layout));
    else
        m_layout->setPolicy(listPolicy(m_layout));
}

// NONMATCHING: zeroes the QModelIndex objects after the first removeRows() with a new constant
void CertificatesListWidget::removeCert(QModelIndex mi)
{
    if (m_filter->mapToSource(mi).isValid())
        m_model->removeRows(m_filter->mapToSource(mi).row(), 1);
    else
        m_model->removeRows(mi.row(), 1);
    m_filter->invalidate();
    if (!m_filter->rowCount())
        m_layout->setPolicy(emptyPolicy(m_layout));
    else
        m_layout->setPolicy(listPolicy(m_layout));
}

void CertificatesListWidget::selectShowCertificates(int idx)
{
    int oldType = m_type;

    if (idx >= 0 && idx < 5) {
        m_type = certificateTypes[idx].type;
        m_filter->selectCertificates((CertificateType)m_type);
        if (oldType != 4) {
            if (!m_filter->rowCount())
                m_layout->setPolicy(emptyPolicy(m_layout));
            else
                m_layout->setPolicy(listPolicy(m_layout));
        }
    }
}

void CertificatesListWidget::modelPopulated()
{
    if (!m_filter->rowCount()) {
        m_layout->setPolicy(emptyPolicy(m_layout));
    } else {
        m_filter->sort(0);
        m_filter->invalidate();
        m_layout->setPolicy(listPolicy(m_layout));
    }
}

MLinearLayoutPolicy *CertificatesListWidget::listPolicy(MLayout *layout)
{
    if (!m_listPolicy) {
        m_listPolicy = new MLinearLayoutPolicy(layout, Qt::Vertical);
        m_listPolicy->addItem(titleLabelWidget());
        m_listPolicy->addItem(separatorWidget("CommonHeaderDividerInverted"));
        m_listPolicy->addItem(separatorWidget("CommonLargeSpacer"));
        m_listPolicy->addItem(listWidget());
        m_listPolicy->addStretch();
    }
    return m_listPolicy;
}

MLinearLayoutPolicy *CertificatesListWidget::emptyPolicy(MLayout *layout)
{
    if (!m_emptyPolicy) {
        m_emptyPolicy = new MLinearLayoutPolicy(layout, Qt::Vertical);
        m_emptyPolicy->addItem(titleLabelWidget());
        m_emptyPolicy->addItem(separatorWidget("CommonHeaderDividerInverted"));
        m_emptyPolicy->addItem(emptyWidget());
    }
    return m_emptyPolicy;
}

MLabel *CertificatesListWidget::titleLabelWidget(bool create)
{
    MLabel *title;
    if (create || !m_title) {
        title = new MLabel();
        title->setStyleName("CommonHeaderInverted");
        //% "Certificates"
        title->setText(qtTrId("qtn_certman_certificatemanagertitle"));
        if (!create)
            m_title = title;
    } else {
        title = m_title;
    }
    return title;
}

MLabel *CertificatesListWidget::emptyWidget()
{
    //% "No items"
    MLabel *label = new MLabel(qtTrId("qtn_certman_noitems"));
    label->setStyleName("CommonEmptyStateTitleInverted");
    label->setObjectName("EmptyLabel");
    label->setWordWrap(true);
    label->setAlignment(Qt::AlignCenter);
    label->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    return label;
}

CertificatesListWidget::~CertificatesListWidget()
{
}

MSeparator *CertificatesListWidget::separatorWidget(const QString &styleName)
{
    MSeparator *separator = new MSeparator(this);
    separator->setStyleName(styleName);
    return separator;
}

void CertificatesListWidget::listItemSelected(const QModelIndex &mi)
{
    emit certificateSelected(mi);
    listWidget()->selectionModel()->clearSelection();
    if (!mi.data(RemovableRole).toInt())
        emit changeWidget(RootDetailsPage);
    else
        emit changeWidget(DetailsPage);
}

CertificatesList *CertificatesListWidget::listWidget()
{
    if (!m_list) {
        m_list = new CertificatesList(this);
        m_model = new CertificatesModel();
        m_filter = new CertificatesFilterModel();
        connect(m_model, SIGNAL(modelPopulated()), this, SLOT(modelPopulated()));
        m_model->populate();
        m_filter->setSourceModel(m_model);
        m_filter->setSortRole(SortNameRole);
        m_list->setItemModel(m_filter);
    }
    return m_list;
}

void CertificatesListWidget::gotoPage(int page)
{
    emit changeWidget(page);
}
