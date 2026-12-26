#include "nfcapplicationselectiondialog.h"
#include <MDesktopEntry>
#include <MImageWidget>
#include <MLabel>
#include <MList>
#include <QFileInfo>
#include <QGraphicsLinearLayout>
#include <QItemSelectionModel>
#include <QPixmap>

namespace ConnUi {

void ApplicationItemCreator::updateCell(const QModelIndex &index, MWidget *cell) const
{
    MListItem *item = qobject_cast<MListItem *>(cell);
    QStringList data = index.data().value<QStringList>();

    item->setStyleName("CommonPanelInverted");
    QGraphicsLinearLayout *layout = new QGraphicsLinearLayout(Qt::Horizontal);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    QString iconName = data[0];
    MImageWidget *icon = new MImageWidget;
    if (QFileInfo(iconName).isRelative()) {
        icon->setImage(iconName);
    } else {
        icon->setPixmap(QPixmap(iconName));
    }
    icon->setStyleName("CommonMainIcon");
    layout->addItem(icon);
    layout->setAlignment(icon, Qt::AlignCenter);

    MLabel *label = new MLabel(data[1]);
    label->setStyleName("CommonSingleTitleInverted");
    layout->addItem(label);
    layout->setAlignment(label, Qt::AlignLeft | Qt::AlignVCenter);
    layout->addStretch();
    item->setLayout(layout);
}

NfcApplicationSelectionDialogPrivate::NfcApplicationSelectionDialogPrivate(const QStringList &applications)
    : QStandardItemModel(0, 1)
{
    foreach (const QString &application, applications) {
        QString fileName = QString("/usr/share/applications/%1.desktop").arg(application);
        if (!QFileInfo(fileName).exists()) {
            qWarning("NfcApplicationSelectionDialog: No desktop file provided for '%s'",
                     application.toLocal8Bit().constData());
            continue;
        }
        MDesktopEntry entry(fileName);
        if (entry.name().isEmpty() || entry.icon().isEmpty()) {
            continue;
        }
        QStringList data;
        data.append(entry.icon());
        data.append(entry.name());
        data.append(application);
        QStandardItem *item = new QStandardItem;
        item->setData(data, Qt::DisplayRole);
        appendRow(item);
    }
}

NfcApplicationSelectionDialog::NfcApplicationSelectionDialog(const QStringList &applications, int selected)
    : MDialog(qtTrId("qtn_nfc_tags_selapp_tit"), M::OkButton),
      d_ptr(new NfcApplicationSelectionDialogPrivate(applications))
{
    setTitleBarIconId("icon-m-service-nfc");

    QGraphicsLinearLayout *layout = new QGraphicsLinearLayout(Qt::Vertical);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    MLabel *label = new MLabel(qtTrId("qtn_nfc_tags_handler_nfc"));
    label->setStyleName("CommonBodyTextInverted");
    label->setWordWrap(true);
    layout->addItem(label);

    d_ptr->list = new MList;
    d_ptr->list->setItemModel(d_ptr);
    d_ptr->list->setCellCreator(new ApplicationItemCreator);
    d_ptr->list->setSelectionMode(MList::SingleSelection);
    if (d_ptr->rowCount() > selected) {
        d_ptr->list->selectItem(d_ptr->index(selected, 0));
    } else {
        d_ptr->list->selectItem(d_ptr->index(0, 0));
    }
    layout->addItem(d_ptr->list);

    MWidget *widget = new MWidget;
    widget->setLayout(layout);
    setCentralWidget(widget);
}

void NfcApplicationSelectionDialog::done(int result)
{
    QModelIndex index = d_ptr->list->selectionModel()->selectedRows().first();
    if (index.isValid()) {
        d_ptr->selectedApplication = d_ptr->data(index).toStringList()[2];
    }
    MDialog::done(result);
}

NfcApplicationSelectionDialog::~NfcApplicationSelectionDialog()
{
    delete d_ptr;
}

QString NfcApplicationSelectionDialog::selectedApplication() const
{
    return d_ptr->selectedApplication;
}

}
