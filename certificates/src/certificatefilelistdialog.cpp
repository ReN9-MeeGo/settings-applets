#include "certificatefilelistdialog.h"
#include "certificatefilelist.h"
#include "certificatefilemodel.h"
#include "certificatepages.h"
#include <MLabel>
#include <MLayout>
#include <MLinearLayoutPolicy>
#include <MProgressIndicator>
#include <MSeparator>
#include <QItemSelectionModel>

CertificateFileListDialog::CertificateFileListDialog(QGraphicsWidget *parent)
    : DcpStylableWidget(parent),
      m_model(0),
      m_list(0),
      m_layout(0),
      m_spinner(0),
      m_title(0),
      m_spinnerPolicy(0),
      m_listPolicy(0),
      m_emptyPolicy(0)
{
    m_paths = QStringList("/home/user/");
    initWidget();
}

void CertificateFileListDialog::initWidget()
{
    m_layout = new MLayout();
    m_layout->setContentsMargins(0, 0, 0, 0);
    m_layout->setPolicy(spinnerPolicy(m_layout));
    setLayout(m_layout);
    setProgressIndicatorVisible(true);
    connect(listWidget(), SIGNAL(itemClicked(QModelIndex)), this, SLOT(fileItemClicked(QModelIndex)));
}

MLinearLayoutPolicy *CertificateFileListDialog::spinnerPolicy(MLayout *layout)
{
    if (!m_spinnerPolicy) {
        m_spinnerPolicy = new MLinearLayoutPolicy(layout, Qt::Vertical);
        m_spinnerPolicy->addItem(titleLabelWidget());
        m_spinnerPolicy->addItem(separatorWidget());
        m_spinnerPolicy->addStretch();
        m_spinnerPolicy->addItem(spinnerWidget());
        m_spinnerPolicy->setAlignment(spinnerWidget(), Qt::AlignCenter);
        m_spinnerPolicy->addStretch();
    }
    return m_spinnerPolicy;
}

MProgressIndicator *CertificateFileListDialog::spinnerWidget()
{
    if (!m_spinner) {
        m_spinner = new MProgressIndicator(this, MProgressIndicator::spinnerType);
        m_spinner->setUnknownDuration(true);
        m_spinner->setObjectName("fileListSpinner");
        m_spinner->setStyleName("CommonLargeSpinnerInverted");
    }
    return m_spinner;
}

CertificateFileListDialog::~CertificateFileListDialog()
{
}

void CertificateFileListDialog::modelPopulated()
{
    setProgressIndicatorVisible(false);
    if (!m_model->rowCount())
        m_layout->setPolicy(emptyPolicy(m_layout));
    else
        m_layout->setPolicy(listPolicy(m_layout));
}

MLinearLayoutPolicy *CertificateFileListDialog::listPolicy(MLayout *layout)
{
    if (!m_listPolicy) {
        m_listPolicy = new MLinearLayoutPolicy(layout, Qt::Vertical);
        m_listPolicy->addItem(titleLabelWidget());
        m_listPolicy->addItem(separatorWidget());
        m_listPolicy->addItem(listWidget());
        m_listPolicy->addStretch();
    }
    return m_listPolicy;
}

MLinearLayoutPolicy *CertificateFileListDialog::emptyPolicy(MLayout *layout)
{
    if (!m_emptyPolicy) {
        m_emptyPolicy = new MLinearLayoutPolicy(layout, Qt::Vertical);
        m_emptyPolicy->addItem(titleLabelWidget());
        m_emptyPolicy->addItem(separatorWidget());
        m_emptyPolicy->addItem(emptyWidget());
    }
    return m_emptyPolicy;
}

MLabel *CertificateFileListDialog::titleLabelWidget(bool create)
{
    MLabel *title;
    if (create || !m_title) {
        title = new MLabel();
        title->setStyleName("CommonHeaderInverted");
        //% "Add certificate"
        title->setText(qtTrId("qtn_certman_addcert_title"));
        if (!create)
            m_title = title;
    } else {
        title = m_title;
    }
    return title;
}

MSeparator *CertificateFileListDialog::separatorWidget()
{
    MSeparator *separator = new MSeparator(this);
    separator->setStyleName("CommonHeaderDividerInverted");
    return separator;
}

MLabel *CertificateFileListDialog::emptyWidget()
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

void CertificateFileListDialog::fileItemClicked(const QModelIndex &idx)
{
    emit fileSelected(idx);
    listWidget()->selectionModel()->clearSelection();
    emit changeWidget(InstallPage);
}

CertificateFileList *CertificateFileListDialog::listWidget()
{
    if (!m_list) {
        m_list = new CertificateFileList(this);
        m_model = new CertificateFileModel();
        connect(m_model, SIGNAL(modelPopulated()), this, SLOT(modelPopulated()));
        m_model->populate(m_paths);
        m_list->setItemModel(m_model);
    }
    return m_list;
}

bool CertificateFileListDialog::back()
{
    return true;
}
