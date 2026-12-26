#include "internetstatuswidget.h"
#include "internetstatuswidget_p.h"
#include "connectionwatcher.h"
#include "inetsettingsmodel.h"
#include "internetaccesspointfactory.h"
#include "internetstatisticsreporter.h"
#include <connectivitysettings.h>
#include <offlinemode.h>
#include <MImageWidget>
#include <MLabel>
#include <MLayout>
#include <MLinearLayoutPolicy>
#include <MProgressIndicator>
#include <QTimer>

namespace ConnUi {

static const int STATISTICS_INTERVAL = 2;
static const int CONNECTION_STATUS_TIMEOUT = 2000;

InternetStatusWidget::~InternetStatusWidget()
{
}

void InternetStatusWidget::enterDisplayEvent()
{
    InternetStatusWidgetPrivate *d = d_ptr;
    d->displayed = true;
    d->updateStatusReporter();
    d->updateNameLabel();
}

InternetStatusWidget::InternetStatusWidget(QGraphicsItem *parent)
    : MListItem(parent),
      d_ptr(new InternetStatusWidgetPrivate(this))
{
    InternetStatusWidgetPrivate *d = d_ptr;

    setStyleName("CommonPanel");

    d->nameLabel = new MLabel;
    d->nameLabel->setStyleName("CommonTitleInverted");
    d->nameLabel->setTextElide(true);

    d->statusLabel = new MLabel;
    d->statusLabel->setTextElide(true);
    d->statusLabel->setStyleName("CommonSubTitleInverted");
    d->statusLabel->setAlignment(Qt::AlignLeft | Qt::AlignTop);

    MLayout *labelLayout = new MLayout;
    d->singleLinePolicy = new MLinearLayoutPolicy(labelLayout, Qt::Vertical);
    d->singleLinePolicy->addItem(d->nameLabel, Qt::AlignVCenter);
    d->twoLinePolicy = new MLinearLayoutPolicy(labelLayout, Qt::Vertical);
    d->twoLinePolicy->addItem(d->nameLabel);
    d->twoLinePolicy->addItem(d->statusLabel);
    d->twoLinePolicy->addStretch();

    d->icon = new MImageWidget;
    d->icon->setStyleName("CommonMainIcon");

    d->spinner = new MProgressIndicator(this, MProgressIndicator::spinnerType);
    d->spinner->setStyleName("CommonListItemSpinnerInverted");

    MLayout *layout = new MLayout;
    layout->setContentsMargins(0, 0, 0, 0);
    d->spinnerPolicy = new MLinearLayoutPolicy(layout, Qt::Horizontal);
    d->spinnerPolicy->setContentsMargins(32, 0, 0, 0);
    d->spinnerPolicy->addItem(d->spinner, Qt::AlignVCenter);
    d->spinnerPolicy->addItem(labelLayout, Qt::AlignCenter);
    d->spinnerPolicy->addStretch();
    d->iconPolicy = new MLinearLayoutPolicy(layout, Qt::Horizontal);
    d->iconPolicy->addItem(d->icon);
    d->iconPolicy->addItem(labelLayout, Qt::AlignCenter);
    d->iconPolicy->addStretch();
    setLayout(layout);

    d->watcher = new ConnectionWatcher(this);
    connect(d->watcher, SIGNAL(connecting(InternetAccessPoint)), d, SLOT(connecting(InternetAccessPoint)));
    connect(d->watcher, SIGNAL(connected(InternetAccessPoint)), d, SLOT(connected(InternetAccessPoint)));
    connect(d->watcher, SIGNAL(disconnected(InternetAccessPoint)), d, SLOT(disconnected(InternetAccessPoint)));

    d->offlineMode = new OfflineMode(this);
    connect(d->offlineMode, SIGNAL(status(bool)), d, SLOT(updateNameLabel()));
    connect(d->offlineMode, SIGNAL(status(bool)), d, SLOT(updateIcon()));

    QTimer::singleShot(CONNECTION_STATUS_TIMEOUT, d, SLOT(connectionStatusTimeout()));
}

void InternetStatusWidgetPrivate::connected(const InternetAccessPoint &newIap)
{
    if (!newIap.isValid()) {
        qWarning("InternetStatusWidgetPrivate: connected IAP is not valid");
        return;
    }
    iap = newIap;
    isConnecting = false;
    updateNameLabel();
    updateIcon();
    updateStatusReporter();
    delete iapSettings;
    iapSettings = new ConnectivitySettings(ConnectivitySettings::Connection, iap.id());
    connect(iapSettings, SIGNAL(valueChanged(QString)), this, SLOT(valueChanged(QString)));
}

void InternetStatusWidgetPrivate::clearWidgets()
{
    signalStrength = -1;
    iap = InternetAccessPoint();
    updateNameLabel();
    updateIcon();
    updateStatusReporter();
}

void InternetStatusWidgetPrivate::updateNameLabel()
{
    QString name;
    QString status;

    if (offlineMode->currentStatus() == OfflineMode::On) {
        status = qtTrId("qtn_conn_smp_flight_mode");
    } else if (isConnecting) {
        status = qtTrId("qtn_conn_connecting");
    }
    if (iap.isValid()) {
        name = iap.name();
        if (status.isEmpty()) {
            status = qtTrId("qtn_conn_smp_connected");
        }
    } else if (timedOut) {
        name = qtTrId("qtn_conn_smp_no_connection");
    }

    nameLabel->setText(name);
    if (!status.isEmpty()) {
        statusLabel->setText(status);
        twoLinePolicy->activate();
        nameLabel->setStyleName("CommonTitleInverted");
    } else {
        singleLinePolicy->activate();
        nameLabel->setStyleName("CommonSingleTitleInverted");
    }

    if (isConnecting || !timedOut) {
        spinnerPolicy->activate();
        spinner->setUnknownDuration(true);
    } else {
        iconPolicy->activate();
        spinner->reset();
    }
}

void InternetStatusWidgetPrivate::disconnected(const InternetAccessPoint &oldIap)
{
    if (!oldIap.isValid() || oldIap == iap) {
        delete iapSettings;
        iapSettings = 0;
        isConnecting = false;
        clearWidgets();
    }
}

InternetStatusWidgetPrivate::InternetStatusWidgetPrivate(QObject *parent)
    : QObject(parent),
      nameLabel(0),
      statusLabel(0),
      icon(0),
      watcher(0),
      iapSettings(0),
      reporter(0),
      settingsModel(new InetSettingsModel(0)),
      signalStrength(-1),
      displayed(false),
      isConnecting(false),
      iconPolicy(0),
      singleLinePolicy(0),
      twoLinePolicy(0),
      timedOut(false)
{
}

InternetStatusWidgetPrivate::~InternetStatusWidgetPrivate()
{
    delete settingsModel;
    delete iapSettings;
}

void InternetStatusWidgetPrivate::connecting(const InternetAccessPoint &newIap)
{
    if (!newIap.isValid()) {
        qWarning("InternetStatusWidgetPrivate: connecting IAP is not valid");
        return;
    }
    iap = newIap;
    isConnecting = true;
    updateNameLabel();
}

void InternetStatusWidgetPrivate::connectionStatusTimeout()
{
    timedOut = true;
    updateNameLabel();
    updateIcon();
}

void InternetStatusWidgetPrivate::valueChanged(const QString &)
{
    updateNameLabel();
}

void InternetStatusWidgetPrivate::updateStatusReporter()
{
    if (iap.isValid() && displayed) {
        if (!reporter) {
            reporter = new InternetStatisticsReporter(this);
            connect(reporter, SIGNAL(statistics(uint, int, uint, uint)), this, SLOT(statistics(uint, int, uint, uint)));
        }
        reporter->start(STATISTICS_INTERVAL);
    } else {
        if (reporter) {
            reporter->stop();
        }
    }
}

void InternetStatusWidgetPrivate::statistics(uint, int signal, uint, uint)
{
    if (iap.isValid() && signal != signalStrength) {
        signalStrength = signal;
        updateIcon();
    }
}

void InternetStatusWidget::exitDisplayEvent()
{
    d_ptr->displayed = false;
    d_ptr->updateStatusReporter();
}

void InternetStatusWidgetPrivate::updateIcon()
{
    QString image = "icon-m-status-menu-no-internet-connection";
    if (offlineMode->currentStatus() == OfflineMode::On) {
        image = "icon-m-status-menu-flight-mode";
    } else if (iap.isValid()) {
        InternetAccessPointFactory factory;
        image = factory.dataImageName(iap.data(), signalStrength);
    }
    if (image.startsWith("/")) {
        QImage iconImage(image);
        icon->setImage(iconImage);
    } else {
        icon->setImage(image);
    }
}

}
