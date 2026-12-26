#ifndef UNKNOWNFILETYPEDIALOG_H
#define UNKNOWNFILETYPEDIALOG_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MMessageBox>
#include <QString>

class QUrl;

namespace ConnUi {

class UnknownFileTypeDialog : public MMessageBox
{
    Q_OBJECT

public:
    UnknownFileTypeDialog(const QUrl &, const QString &);
    virtual ~UnknownFileTypeDialog();

public:
    void filePath();    // ?

private:
    // members: see notes
};

}

#endif
