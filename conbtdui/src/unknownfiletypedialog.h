#ifndef UNKNOWNFILETYPEDIALOG_H
#define UNKNOWNFILETYPEDIALOG_H

#include <MMessageBox>
#include <QString>

class QUrl;

namespace ConnUi {

class UnknownFileTypeDialogPrivate;

class UnknownFileTypeDialog : public MMessageBox    // sizeof 0x20
{
    Q_OBJECT

public:
    UnknownFileTypeDialog(const QUrl &, const QString &);
    virtual ~UnknownFileTypeDialog();

public:
    QString filePath();

private:
    Q_DECLARE_PRIVATE(UnknownFileTypeDialog)
    UnknownFileTypeDialogPrivate *d_ptr;    // 0x1c
};

}

#endif
