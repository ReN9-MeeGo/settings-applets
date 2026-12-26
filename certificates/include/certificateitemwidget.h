#ifndef CERTIFICATEITEMWIDGET_H
#define CERTIFICATEITEMWIDGET_H

// Interface of libaegis_certman_ui.so.1, whose headers are not public: only what this applet uses.

#include <MListItem>

class CertificateItemWidget : public MListItem
{
    Q_OBJECT

public:
    explicit CertificateItemWidget(QGraphicsItem *parent = 0);
    virtual ~CertificateItemWidget();
};

#endif
