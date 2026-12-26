#ifndef CERTIFICATEPASSWORDDIALOG_H
#define CERTIFICATEPASSWORDDIALOG_H

// Interface of libaegis_certman_ui.so.1, whose headers are not public: only what this applet uses.

#include <MSheet>
#include <QString>

class CertificatePasswordDialog : public MSheet
{
    Q_OBJECT

public:
    enum Type { NotifyDialog, AskPassword, NewPassword, ChangePassword };
    enum LabelType { NoLabel, CertificateLabel };

    CertificatePasswordDialog(Type type, QString name, LabelType label);
    virtual ~CertificatePasswordDialog();
    int exec();
    QString password();
    QString changedPassword();

private:
    void *m_unknown[8];
};

#endif
