#ifndef NFCFILERECEIVESHEET_H
#define NFCFILERECEIVESHEET_H

#include <QList>
#include <QString>
#include <QTime>
#include "simplesheet.h"

class MButton;
class MImageWidget;
class MLabel;
class MProgressIndicator;

namespace ConnUi {

class NfcFileReceiveSheet;

class NfcFileReceiveSheetPrivate    // sizeof 0x30
{

public:
    explicit NfcFileReceiveSheetPrivate(NfcFileReceiveSheet *);

public:
    void setTimeRemaining(const QTime &);
    void createContent();
    float calculateMedianSpeed(float);

private:
    friend class NfcFileReceiveSheet;

    NfcFileReceiveSheet *q_ptr;             // 0x0
    MLabel *remoteDeviceLabel;              // 0x4
    MLabel *fileNameLabel;                  // 0x8
    MLabel *sizeLabel;                      // 0xc
    MLabel *timeLabel;                      // 0x10
    MProgressIndicator *progressIndicator;  // 0x14
    MImageWidget *thumbnail;                // 0x18
    MButton *cancelButton;                  // 0x1c
    qulonglong transferred;                 // 0x20
    QTime time;                             // 0x28
    QList<float> speeds;                    // 0x2c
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
    NfcFileReceiveSheetPrivate *d_ptr;    // 0x20
};

}

#endif
