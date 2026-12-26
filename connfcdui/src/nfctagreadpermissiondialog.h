#ifndef NFCTAGREADPERMISSIONDIALOG_H
#define NFCTAGREADPERMISSIONDIALOG_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MMessageBox>
#include <QString>
#include <QStringList>

class QFileInfo;
class URINDEFRecord;

namespace ConnUi {

class NfcTagReadPermissionDialog : public MMessageBox
{
    Q_OBJECT
    Q_PROPERTY(QString selectedApplication READ selectedApplication)
    Q_PROPERTY(bool directActionSelected READ isDirectActionSelected)

public:
    explicit NfcTagReadPermissionDialog(const QString &);
    NfcTagReadPermissionDialog(const QStringList &, const QString &);
    NfcTagReadPermissionDialog(const URINDEFRecord *, const QString &);
    NfcTagReadPermissionDialog(const QString &, const QString &);
    NfcTagReadPermissionDialog(const QString &, const QFileInfo &);
    virtual ~NfcTagReadPermissionDialog();
    virtual void done(int);
    virtual void createContent(const URINDEFRecord *, const QString &);    // ?
    virtual void createContent(const QString &, const QFileInfo &);    // ?
    virtual void createContent(const QString &);    // ?
    virtual void createContent(const QString &, const QString &);    // ?
    virtual void createContent(const QStringList &);    // ?

public:
    void applicationSelected();    // ?
    bool isDirectActionSelected() const;
    QString selectedApplication() const;

private:
    // members: see notes
};

}

#endif
