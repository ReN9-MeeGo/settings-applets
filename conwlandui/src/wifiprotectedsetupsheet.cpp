#include "wifiprotectedsetupsheet.h"
#include "wifiprotectedsetupprocess.h"
#include <connectionlistitem.h>
#include <connectionwatcher.h>
#include <dividerheader.h>
#include <internetaccesspoint.h>
#include <MLabel>
#include <MLocale>
#include <MProgressIndicator>
#include <MTextEdit>
#include <QTextDocument>
#include <QTextOption>

namespace ConnUi {

static const int ProgressMaximum = 120;    // seconds

class WifiProtectedSetupSheetPrivate : public QObject
{
    Q_OBJECT

public:
    WifiProtectedSetupSheetPrivate(WifiProtectedSetupSheet *q, WifiProtectedSetupProcess *process, InternetAccessPoint *iap)
        : QObject(q),
          q_ptr(q),
          process(process),
          iap(iap),
          watcher(0),
          header(0),
          label(0),
          pinEdit(0),
          progress(0)
    {
        watcher = new ConnectionWatcher(*iap);
        connect(watcher, SIGNAL(connecting(InternetAccessPoint)), this, SLOT(connecting(InternetAccessPoint)));
    }

    void activateProgressBar();

public slots:
    void setSecondsRemaining(int secondsRemaining);
    void connecting(const InternetAccessPoint &iap);

public:
    WifiProtectedSetupSheet *q_ptr;
    WifiProtectedSetupProcess *process;
    InternetAccessPoint *iap;
    ConnectionWatcher *watcher;
    DividerHeader *header;
    MLabel *label;
    MTextEdit *pinEdit;
    MProgressIndicator *progress;
};

// NONMATCHING: the block for the push button method stands in another place.
void WifiProtectedSetupSheet::done(bool result)
{
    WifiProtectedSetupSheetPrivate *d = d_ptr;
    if (result) {
        const bool started = d->process->state() != WifiProtectedSetupProcess::NotStarted;
        if (started) {
            d->process->resetTimer();
        } else if (d->process->method() == WifiProtectedSetupProcess::PushButtonMethod) {
            d->process->start();
            SimpleSheet::done(true);
        }
        d->activateProgressBar();
    } else {
        if (d->process->state() != WifiProtectedSetupProcess::NotStarted) {
            d->process->abort();
        }
        SimpleSheet::done(false);
    }
}

void WifiProtectedSetupSheetPrivate::activateProgressBar()
{
    if (progress) {
        return;
    }
    progress = new MProgressIndicator(0, MProgressIndicator::barType);
    progress->setStyleName("CommonProgressBar");
    progress->setRange(0, ProgressMaximum);
    q_ptr->addItem(progress);
    connect(process, SIGNAL(secondsRemaining(int )), this, SLOT(setSecondsRemaining(int )));
}

QList<MWidget *> WifiProtectedSetupSheet::configurationWidgets()
{
    QList<MWidget *> widgets;
    WifiProtectedSetupSheetPrivate *d = d_ptr;

    ConnectionListItem *item = new ConnectionListItem("ImageCellSecurity", 0);
    item->setTypeImageName("icon-m-common-wlan");
    item->setLabel(ssid());
    item->setSecurityImageName("icon-s-wlan-wpa");
    item->setAcceptedMouseButtons(0);
    widgets.append(item);

    if (!d->header) {
        d->header = new DividerHeader("");
        widgets.append(d->header);
    }
    if (d->label) {
        deleteItem(d->label);
        d->label = 0;
    }
    if (d->pinEdit) {
        deleteItem(d->pinEdit);
        d->pinEdit = 0;
    }

    switch (d->process->method()) {
    case WifiProtectedSetupProcess::PushButtonMethod:
        d->header->label()->setText(qtTrId("qtn_conn_sic_wps_title"));
        d->label = new MLabel(qtTrId("qtn_conn_wps_instruction"));
        d->label->setStyleName("CommonBodyText");
        d->label->setWordWrap(true);
        widgets.append(d->label);
        break;
    case WifiProtectedSetupProcess::PinMethod:
        d->header->label()->setText(qtTrId("qtn_conn_sic_wps_pin_title"));
        d->label = new MLabel(qtTrId("qtn_conn_wps_pin_instruction"));
        d->label->setStyleName("CommonBodyText");
        d->label->setWordWrap(true);
        widgets.append(d->label);
        d->pinEdit = new MTextEdit(MTextEditModel::SingleLine, d->process->pinCode());
        d->pinEdit->setReadOnly(true);
        d->pinEdit->setStyleName("CommonSingleInputFieldLabeled");
        d->pinEdit->setObjectName("PinEdit");
        widgets.append(d->pinEdit);
        if (MLocale::directionForText(d->label->text()) == Qt::RightToLeft) {
            d->label->setAlignment(Qt::AlignRight | Qt::AlignTop);
            d->pinEdit->document()->setDefaultTextOption(QTextOption(Qt::AlignRight));
        }
        break;
    default:
        qWarning("Unsupported WPS method: %d", d->process->method());
        break;
    }

    MWidgetController *spacer = new MWidgetController;
    spacer->setStyleName("CommonLargeSpacer");
    widgets.append(spacer);
    return widgets;
}

WifiProtectedSetupSheet::WifiProtectedSetupSheet(WifiProtectedSetupProcess *process, InternetAccessPoint *iap, QString name)
    : EasyWlanSheet(name),
      d_ptr(new WifiProtectedSetupSheetPrivate(this, process, iap))
{
    setStyleName("Inverted");
    createContent();
}

void WifiProtectedSetupSheetPrivate::setSecondsRemaining(int secondsRemaining)
{
    if (progress) {
        progress->setValue(ProgressMaximum - secondsRemaining);
    }
}

void WifiProtectedSetupSheetPrivate::connecting(const InternetAccessPoint &)
{
    if (process->method() == WifiProtectedSetupProcess::PinMethod) {
        process->start();
    }
    watcher->deleteLater();
    watcher = 0;
}

WifiProtectedSetupSheet::~WifiProtectedSetupSheet()
{
    WifiProtectedSetupSheetPrivate *d = d_ptr;
    if (d->watcher) {
        delete d->watcher;
        d->watcher = 0;
    }
}

}

#include "wifiprotectedsetupsheet.moc"
