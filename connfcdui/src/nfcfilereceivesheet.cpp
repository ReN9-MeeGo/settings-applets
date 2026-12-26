#include "nfcfilereceivesheet.h"
#include <dialoghelperwidget.h>
#include <MButton>
#include <MImageWidget>
#include <MLabel>
#include <MProgressIndicator>
#include <QGraphicsLinearLayout>

namespace ConnUi {

void NfcFileReceiveSheet::setProgress(const QString &transfer, qulonglong transferred, qulonglong total)
{
    Q_UNUSED(transfer);
    QString unit = qtTrId("qtn_comm_kilobytes");
    qulonglong transferredUnits = transferred / 1000;
    qulonglong totalUnits = total / 1000;
    if (transferredUnits > 1000000) {
        unit = qtTrId("qtn_comm_gigabytes");
        transferredUnits /= 1000000;
        totalUnits /= 1000000;
    } else if (transferredUnits > 1000) {
        unit = qtTrId("qtn_comm_megabytes");
        transferredUnits /= 1000;
        totalUnits /= 1000;
    }
    d_ptr->sizeLabel->setText(QString("%L1/%2").arg(transferredUnits).arg(unit.arg(totalUnits)));
    d_ptr->progressIndicator->setMaximum(totalUnits);
    d_ptr->progressIndicator->setMinimum(0);
    d_ptr->progressIndicator->setValue(transferredUnits);

    if (d_ptr->transferred == 0) {
        d_ptr->time.start();
    } else {
        int elapsed = d_ptr->time.restart();
        qulonglong received = transferred - d_ptr->transferred;
        if (elapsed > 0 && received > 0) {
            float speed = d_ptr->calculateMedianSpeed(float(received) / elapsed);
            QTime remaining = QTime().addMSecs((total - transferred) / speed);
            d_ptr->setTimeRemaining(remaining);
        }
    }
    d_ptr->transferred = transferred;
}

void NfcFileReceiveSheetPrivate::setTimeRemaining(const QTime &time)
{
    if (!time.isValid()) {
        qWarning("NfcFileReceiveSheet: Invalid time");
        return;
    }
    QString format;
    if (time.hour() > 0) {
        format = "h:mm:ss";
    } else {
        format = "mm:ss";
    }
    timeLabel->setText(qtTrId("qtn_nfc_receive_time_remaining").arg(time.toString(format)));
}

NfcFileReceiveSheet::NfcFileReceiveSheet()
    : d_ptr(new NfcFileReceiveSheetPrivate(this))
{
    setStyleName("Inverted");
    setTitle(qtTrId("qtn_nfc_receive_tit"));
    setRejectLabel(qtTrId("qtn_comm_command_done"));
}

NfcFileReceiveSheetPrivate::NfcFileReceiveSheetPrivate(NfcFileReceiveSheet *sheet)
    : q_ptr(sheet),
      remoteDeviceLabel(0),
      fileNameLabel(0),
      sizeLabel(0),
      timeLabel(0),
      progressIndicator(0),
      thumbnail(0),
      cancelButton(0),
      transferred(0)
{
    createContent();
}

void NfcFileReceiveSheetPrivate::createContent()
{
    MWidget *widget = new MWidget;
    QGraphicsLinearLayout *layout = new QGraphicsLinearLayout(Qt::Vertical, widget);
    layout->setSpacing(0);
    layout->setContentsMargins(0, 0, 0, 0);

    MWidgetController *filePanel = new MWidgetController;
    filePanel->setStyleName("CommonPanel");
    QGraphicsLinearLayout *fileLayout = new QGraphicsLinearLayout(Qt::Vertical, filePanel);
    fileLayout->setSpacing(0);
    fileLayout->setContentsMargins(0, 0, 0, 0);

    QGraphicsWidget *row = new QGraphicsWidget;
    QGraphicsLinearLayout *rowLayout = new QGraphicsLinearLayout(Qt::Horizontal, row);
    rowLayout->setSpacing(0);
    rowLayout->setContentsMargins(0, 0, 0, 0);
    fileNameLabel = new MLabel;
    fileNameLabel->setStyleName("CommonSubTitle");
    fileNameLabel->setTextElide(true);
    sizeLabel = new MLabel;
    sizeLabel->setStyleName("CommonItemInfo");
    rowLayout->addItem(fileNameLabel);
    rowLayout->setAlignment(fileNameLabel, Qt::AlignLeft);
    rowLayout->addStretch();
    rowLayout->addItem(sizeLabel);
    rowLayout->setAlignment(sizeLabel, Qt::AlignRight);

    remoteDeviceLabel = new MLabel;
    remoteDeviceLabel->setStyleName("CommonTitle");
    remoteDeviceLabel->setTextElide(true);
    fileLayout->addItem(remoteDeviceLabel);
    fileLayout->addItem(row);

    MWidgetController *progressPanel = new MWidgetController;
    progressPanel->setStyleName("CommonPanel");
    progressIndicator = new MProgressIndicator(progressPanel, MProgressIndicator::barType);
    progressIndicator->setStyleName("CommonProgressBarInverted");
    thumbnail = new MImageWidget;
    thumbnail->setStyleName("CommonThumbnail");
    QGraphicsLinearLayout *progressLayout = new QGraphicsLinearLayout(Qt::Horizontal, progressPanel);
    progressLayout->setSpacing(0);
    progressLayout->addItem(thumbnail);
    progressLayout->setStretchFactor(thumbnail, 0);
    progressLayout->addItem(progressIndicator);
    progressLayout->setStretchFactor(progressIndicator, 1);
    progressLayout->setAlignment(progressIndicator, Qt::AlignVCenter);

    MWidgetController *timePanel = new MWidgetController;
    timePanel->setStyleName("CommonSmallPanel");
    timeLabel = new MLabel;
    timeLabel->setStyleName("CommonSubTitle");
    timeLabel->setAlignment(Qt::AlignTop);
    QGraphicsLinearLayout *timeLayout = new QGraphicsLinearLayout(Qt::Horizontal, timePanel);
    timeLayout->setSpacing(0);
    timeLayout->setContentsMargins(0, 0, 0, 0);
    timeLayout->addItem(timeLabel);

    cancelButton = new MButton(qtTrId("qtn_comm_cancel"));
    cancelButton->setStyleName("CommonSingleButton");
    QObject::connect(cancelButton, SIGNAL(clicked()), q_ptr, SIGNAL(transferCanceled()));

    layout->addItem(filePanel);
    layout->addItem(progressPanel);
    layout->addItem(timePanel);
    layout->addItem(cancelButton);
    layout->setAlignment(cancelButton, Qt::AlignCenter);
    q_ptr->setContent(new DialogHelperWidget(widget));
}

void NfcFileReceiveSheet::setRemoteDeviceName(const QString &name)
{
    d_ptr->remoteDeviceLabel->setText(qtTrId("qtn_nfc_receive_text").arg(name));
}

float NfcFileReceiveSheetPrivate::calculateMedianSpeed(float speed)
{
    if (speeds.count() >= 10) {
        speeds.removeFirst();
    }
    speeds.append(speed);
    if (speeds.count() < 3) {
        return speed;
    }
    QList<float> sorted = speeds;
    qSort(sorted);
    return sorted[sorted.count() / 2];
}

NfcFileReceiveSheet::~NfcFileReceiveSheet()
{
}

void NfcFileReceiveSheet::setThumbnailImage(const QString &iconId)
{
    d_ptr->thumbnail->setImage(iconId);
}

void NfcFileReceiveSheet::setFileName(const QString &fileName)
{
    d_ptr->fileNameLabel->setText(fileName);
}

}
