#ifndef CERTIFICATEFILELIST_H
#define CERTIFICATEFILELIST_H

// Interface of libaegis_certman_ui.so.1, whose headers are not public: only what this applet uses.

#include <MList>

class CertificateFileList : public MList
{
    Q_OBJECT

public:
    explicit CertificateFileList(MWidget *parent);
    virtual ~CertificateFileList();

private:
    void *m_unknown;
};

#endif
