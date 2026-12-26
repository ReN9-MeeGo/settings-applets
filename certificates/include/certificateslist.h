#ifndef CERTIFICATESLIST_H
#define CERTIFICATESLIST_H

// Interface of libaegis_certman_ui.so.1, whose headers are not public: only what this applet uses.

#include <MList>

class CertificatesList : public MList
{
    Q_OBJECT

public:
    explicit CertificatesList(MWidget *parent);
    virtual ~CertificatesList();

private:
    void *m_unknown;
};

#endif
