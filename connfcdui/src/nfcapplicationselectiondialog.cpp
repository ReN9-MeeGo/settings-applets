#include "nfcapplicationselectiondialog.h"
#include <MAbstractCellCreator>
#include <MDesktopEntry>
#include <MImageWidget>
#include <MLabel>
#include <MList>
#include <MListItem>
#include <QFileInfo>
#include <QGraphicsLinearLayout>
#include <QItemSelectionModel>
#include <QModelIndex>
#include <QPixmap>
#include <QStandardItemModel>

namespace ConnUi {

class ApplicationItemCreator : public MAbstractCellCreator<MListItem>
{

public:
    virtual void updateCell(const QModelIndex &index, MWidget *cell) const
    {
        MListItem *item = qobject_cast<MListItem *>(cell);
        QVariant value = index.data();
        QStringList data = value.value<QStringList>();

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
};

class NfcApplicationSelectionDialogPrivate    // sizeof 0x10
{

public:
    explicit NfcApplicationSelectionDialogPrivate(const QStringList &applications)
        : model(0, 1)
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
            model.appendRow(item);
        }
    }

    QStandardItemModel model;       // 0x0
    MList *list;                    // 0x8
    QString selectedApplication;    // 0xc
};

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

    MList *&list = d_ptr->list;
    list = new MList;
    list->setItemModel(&d_ptr->model);
    list->setCellCreator(new ApplicationItemCreator());
    list->setSelectionMode(MList::SingleSelection);
    if (d_ptr->model.rowCount() > selected) {
        list->selectItem(d_ptr->model.index(selected, 0));
    } else {
        list->selectItem(d_ptr->model.index(0, 0));
    }
    layout->addItem(list);

    MWidget *widget = new MWidget;
    widget->setLayout(layout);
    setCentralWidget(widget);
}

void NfcApplicationSelectionDialog::done(int result)
{
    NfcApplicationSelectionDialogPrivate *d = d_ptr;
#ifndef NON_MATCHING
    QModelIndex index = d->list->selectionModel()->selectedRows().first();
    if (index.isValid()) {
#else
    QModelIndexList rows = d->list->selectionModel()->selectedRows();
    if (!rows.isEmpty()) {
        QModelIndex index = rows.first();
#endif
        QStringList data = d->model.data(index).toStringList();
        d->selectedApplication = data[2];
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
