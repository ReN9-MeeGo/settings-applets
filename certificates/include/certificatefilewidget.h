#ifndef CERTIFICATEFILEWIDGET_H
#define CERTIFICATEFILEWIDGET_H

// Interface of libaegis_certman_ui.so.1, whose headers are not public: only what this applet uses.

#include <MWidget>
#include <QModelIndex>

class CertificateFile;
class CertificateItem;

class CertificateFileWidget : public MWidget
{
    Q_OBJECT

public:
    explicit CertificateFileWidget(MWidget *parent = 0);
    virtual ~CertificateFileWidget();
    bool setFile(CertificateFile *file);
    QModelIndex index(CertificateItem *item);

signals:
    void certificateSelected(const QModelIndex &index);
    void installCertificates(const QModelIndexList &indexes);
    void operationCancelled();

private:
    void *m_unknown[9];
};

#endif
