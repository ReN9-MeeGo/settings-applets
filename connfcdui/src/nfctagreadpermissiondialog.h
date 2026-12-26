#ifndef NFCTAGREADPERMISSIONDIALOG_H
#define NFCTAGREADPERMISSIONDIALOG_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MMessageBox>
#include <QObject>
#include <QString>
#include <QStringList>

class QFileInfo;
class URINDEFRecord;

namespace ConnUi {

class NfcTagReadPermissionDialog : public MMessageBox
{
    Q_OBJECT
    Q_PROPERTY(QString selectedApplication READ selectedApplication)
    Q_PROPERTY(bool directActionSelected READ directActionSelected)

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
    void isDirectActionSelected() const;    // ?
    QString selectedApplication() const;

private:
    // members: see notes
};

class NfcTagReadPermissionDialogPrivate : public QObject    // sizeof 0x24
{
    Q_OBJECT

public:
    explicit NfcTagReadPermissionDialogPrivate(NfcTagReadPermissionDialog *);
    virtual ~NfcTagReadPermissionDialogPrivate();

public slots:
    void applicationSelectionFinished(int result);

public:
    void getApplicationInfo(const QString &, QString &, QString &) const;    // ?
    void createContent(const QString &, const QString &, const QString &);    // ?
    void addLeftToRightMark(QString &);    // ?

private:
    // members: see notes
};

}

#endif
