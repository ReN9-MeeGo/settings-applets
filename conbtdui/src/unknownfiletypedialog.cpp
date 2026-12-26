#include "unknownfiletypedialog.h"
#include <MButton>
#include <QUrl>

namespace ConnUi {

struct UnknownFileTypeDialogPrivate
{
    QString fileName;
    QUrl url;
};

UnknownFileTypeDialog::UnknownFileTypeDialog(const QUrl &url, const QString &fileName)
    : MMessageBox(qtTrId("qtn_nfc_receive_unknown_tit"), qtTrId("qtn_nfc_receive_unknown_txt").arg(fileName),
                  M::OkButton),
      d_ptr(new UnknownFileTypeDialogPrivate)
{
    d_ptr->url = url;
    d_ptr->fileName = fileName;
    button(M::OkButton)->setText(qtTrId("qtn_comm_command_delete"));
}

UnknownFileTypeDialog::~UnknownFileTypeDialog()
{
    delete d_ptr;
}

QString UnknownFileTypeDialog::filePath()
{
    return d_ptr->url.toLocalFile();
}

}
