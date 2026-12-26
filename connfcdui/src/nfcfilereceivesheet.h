#ifndef NFCFILERECEIVESHEET_H
#define NFCFILERECEIVESHEET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QString>
#include <QTime>
#include "simplesheet.h"

namespace ConnUi {

class NfcFileReceiveSheet;

class NfcFileReceiveSheetPrivate    // sizeof 0x30
{

public:
    explicit NfcFileReceiveSheetPrivate(NfcFileReceiveSheet *);

public:
    void setTimeRemaining(const QTime &);
    void createContent();    // ?
    void calculateMedianSpeed(float);    // ?

private:
    // members: see notes
};

class NfcFileReceiveSheet : public SimpleSheet
{
    Q_OBJECT

public:
    NfcFileReceiveSheet();
    virtual ~NfcFileReceiveSheet();

signals:
    void transferCanceled();

public slots:
    void setProgress(const QString &transfer, qulonglong transferred, qulonglong total);
    void setRemoteDeviceName(const QString &name);
    void setThumbnailImage(const QString &iconId);
    void setFileName(const QString &fileName);

private:
    // members: see notes
};

}

#endif
