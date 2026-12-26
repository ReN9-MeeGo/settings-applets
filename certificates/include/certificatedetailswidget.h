#ifndef CERTIFICATEDETAILSWIDGET_H
#define CERTIFICATEDETAILSWIDGET_H

// Interface of libaegis_certman_ui.so.1, whose headers are not public: only what this applet uses.

#include <MWidget>

class CertificateItem;

class CertificateDetailsWidget : public MWidget
{
    Q_OBJECT

public:
    explicit CertificateDetailsWidget(MWidget *parent = 0);
    virtual ~CertificateDetailsWidget();
    void setCertificate(CertificateItem *item);

signals:
    void certificateSelected(CertificateItem *item);

private:
    void *m_unknown[4];
};

#endif
