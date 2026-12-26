#ifndef CERTIFICATEFILE_H
#define CERTIFICATEFILE_H

// Interface of libaegis_certman_ui.so.1, whose headers are not public: only what this applet uses.

#include <QObject>
#include <QMetaType>

class CertificateFile : public QObject
{
    Q_OBJECT

public:
    CertificateFile();
    virtual ~CertificateFile();
};

Q_DECLARE_METATYPE(CertificateFile *)

#endif
