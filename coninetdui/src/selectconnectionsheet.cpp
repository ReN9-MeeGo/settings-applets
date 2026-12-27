#include "selectconnectionsheet.h"
#include "changetomanualdialog.h"
#include "connectionlist.h"
#include "connectionmodel.h"
#include "connectionwatcher.h"
#include "flatconnectionuimodel.h"
#include "internetstatuswidget.h"
#include "scanresult.h"
#include <dialoghelperwidget.h>
#include <MButton>
#include <MLabel>
#include <MLayout>
#include <MLinearLayoutPolicy>
#include <MSeparator>
#include <QItemSelectionModel>

namespace ConnUi {

class SelectConnectionSheetPrivate : public QObject
{
    Q_OBJECT

public:
    explicit SelectConnectionSheetPrivate(SelectConnectionSheet *q)
        : QObject(0),
          q_ptr(q),
          model(0),
          list(0),
          disconnectedPolicy(0),
          connectedPolicy(0),
          watcher(0)
    {
    }

    SelectConnectionSheet *q_ptr;
    ConnectionModel *model;
    ConnectionList *list;
    MLinearLayoutPolicy *disconnectedPolicy;
    MLinearLayoutPolicy *connectedPolicy;
    ConnectionWatcher *watcher;
    InternetAccessPoint iap;

public slots:
    void checkSelection()
    {
        SelectConnectionSheet *q = q_ptr;
        if (list->selectionModel()->hasSelection()) {
            q->setAcceptEnabled(true);
        } else {
            q->setAcceptEnabled(false);
        }
    }

    void disconnectButtonClicked()
    {
        SelectConnectionSheet *q = q_ptr;
        if (iap.isAutoConnect()) {
            ChangeToManualDialog *dialog = new ChangeToManualDialog;
            connect(dialog, SIGNAL(finished(int)), this, SLOT(changeToManualDialogFinished(int)));
            dialog->appear(MSceneWindow::DestroyWhenDone);
        } else {
            q->reject();
            iap.disconnect();
        }
    }

    void changeToManualDialogFinished(int result)
    {
        SelectConnectionSheet *q = q_ptr;
#ifndef NON_MATCHING
        // the dialog has only Yes and No
        if (result == M::OkButton && iap.isValid()) {
#else
        if (result == M::YesButton && iap.isValid()) {
#endif
            iap.setProperty("autoconnect", false);
            q->reject();
            iap.disconnect();
        }
    }

    void disconnected(const InternetAccessPoint &iap)
    {
        if (!iap.isValid() || iap == this->iap) {
            this->iap = InternetAccessPoint();
            disconnectedPolicy->activate();
        }
    }

    void connected(const InternetAccessPoint &iap)
    {
        this->iap = iap;
        connectedPolicy->activate();
    }
};

SelectConnectionSheet::SelectConnectionSheet(QGraphicsItem *)
    : d_ptr(new SelectConnectionSheetPrivate(this))
{
    createContent();
}

SelectConnectionSheet::SelectConnectionSheet(ConnectionModel *model, QGraphicsItem *)
    : d_ptr(new SelectConnectionSheetPrivate(this))
{
    d_ptr->model = model;
    createContent();
}

void SelectConnectionSheet::createContent()
{
    SelectConnectionSheetPrivate *d = d_ptr;

    setRejectLabel(qtTrId("qtn_comm_cancel"));
    setAcceptLabel(qtTrId("qtn_conn_connect"));
    setStyleName("Inverted");

    MWidget *widget = new MWidget;

    if (d->model) {
        d->model->setParent(this);
    } else {
        d->model = new ConnectionModel(this);
    }
    d->model->setFoundConnectionsMode();

    d->list = new ConnectionList;
    d->list->setEditActionEnabled(true);
    d->list->setFollowSelectionEnabled(true);
    d->list->setInternetAccessPointCreationEnabled(false);
    d->list->setConnectionModel(d->model, new FlatConnectionUiModel(d->model, 0));
    connect(d->list, SIGNAL(internetAccessPointSelected()), this, SIGNAL(internetAccessPointSelected()));
    connect(d->list, SIGNAL(internetAccessPointEditSelected()), this, SIGNAL(internetAccessPointEditSelected()));
    connect(d->list->selectionModel(), SIGNAL(selectionChanged(QItemSelection,QItemSelection)),
            d, SLOT(checkSelection()));
    d->checkSelection();
    connect(d->model, SIGNAL(scanStarted()), this, SLOT(showProgressIndicator()));
    connect(d->model, SIGNAL(scanStopped()), this, SLOT(hideProgressIndicator()));
    if (d->model->isScanning()) {
        showProgressIndicator();
    }

    InternetStatusWidget *statusWidget = new InternetStatusWidget;
    statusWidget->setAcceptedMouseButtons(0);

    MButton *disconnectButton = new MButton(qtTrId("qtn_conn_disconnect"));
    disconnectButton->setStyleName("CommonSingleButton");
    connect(disconnectButton, SIGNAL(clicked(bool)), d, SLOT(disconnectButtonClicked()));

    MSeparator *separator = new MSeparator;
    separator->setStyleName("CommonItemDivider");

    MLabel *title = new MLabel(qtTrId("qtn_conn_sic_title"));
    title->setStyleName("CommonHeader");

    MLayout *layout = new MLayout;
    layout->setContentsMargins(0, 0, 0, 0);
    widget->setLayout(layout);

    d->disconnectedPolicy = new MLinearLayoutPolicy(layout, Qt::Vertical);
    d->disconnectedPolicy->setSpacing(0);
    d->disconnectedPolicy->addItem(title);
    d->disconnectedPolicy->addItem(d->list);

    d->connectedPolicy = new MLinearLayoutPolicy(layout, Qt::Vertical);
    d->connectedPolicy->setSpacing(0);
    d->connectedPolicy->addItem(statusWidget);
    d->connectedPolicy->addItem(disconnectButton, Qt::AlignHCenter);
    d->connectedPolicy->addItem(separator);
    d->connectedPolicy->addItem(d->list);

    setContent(new DialogHelperWidget(widget));

    d->watcher = new ConnectionWatcher(this);
    connect(d->watcher, SIGNAL(connected(InternetAccessPoint)), d, SLOT(connected(InternetAccessPoint)));
    connect(d->watcher, SIGNAL(disconnecting(InternetAccessPoint)), d, SLOT(disconnected(InternetAccessPoint)));
    connect(d->watcher, SIGNAL(disconnected(InternetAccessPoint)), d, SLOT(disconnected(InternetAccessPoint)));
}

SelectConnectionSheet::~SelectConnectionSheet()
{
    delete d_ptr;
}

QList<ScanResult> SelectConnectionSheet::selectedScanResults() const
{
    return d_ptr->list->selectedScanResults();
}

void SelectConnectionSheet::showProgressIndicator()
{
    setProgressIndicatorVisible(true);
}

void SelectConnectionSheet::hideProgressIndicator()
{
    setProgressIndicatorVisible(false);
}

ConnectionModel *SelectConnectionSheet::model() const
{
    return d_ptr->model;
}

}

#include "selectconnectionsheet.moc"
