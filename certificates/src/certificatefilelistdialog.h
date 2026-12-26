#ifndef CERTIFICATEFILELISTDIALOG_H
#define CERTIFICATEFILELISTDIALOG_H

#include <DcpStylableWidget>
#include <QModelIndex>

class CertificateFileList;
class CertificateFileModel;
class MLabel;
class MLayout;
class MLinearLayoutPolicy;
class MProgressIndicator;
class MSeparator;
class QGraphicsWidget;

class CertificateFileListDialog : public DcpStylableWidget    // sizeof 0x44
{
    Q_OBJECT

public:
    explicit CertificateFileListDialog(QGraphicsWidget *);
    virtual ~CertificateFileListDialog();
    virtual bool back();

signals:
    void fileSelected(const QModelIndex &idx);

public slots:
    void fileItemClicked(const QModelIndex &idx);
    void modelPopulated();

public:
    void initWidget();
    MLinearLayoutPolicy *spinnerPolicy(MLayout *);
    MProgressIndicator *spinnerWidget();
    MLinearLayoutPolicy *listPolicy(MLayout *);
    MLinearLayoutPolicy *emptyPolicy(MLayout *);
    MLabel *titleLabelWidget(bool create = false);
    MSeparator *separatorWidget();
    MLabel *emptyWidget();
    CertificateFileList *listWidget();

private:
    CertificateFileModel *m_model;
    CertificateFileList *m_list;
    MLayout *m_layout;
    MProgressIndicator *m_spinner;
    MLabel *m_title;
    MLinearLayoutPolicy *m_spinnerPolicy;
    MLinearLayoutPolicy *m_listPolicy;
    MLinearLayoutPolicy *m_emptyPolicy;
    QStringList m_paths;
};

#endif
