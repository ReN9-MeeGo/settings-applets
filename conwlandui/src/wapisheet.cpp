#include "wapisheet.h"
#include "wapicertificatemodel.h"
#include "wapipresharedkeytextedit.h"
#include "wapipskpropertymapper.h"
#include <connectionlistitem.h>
#include <simpleframe.h>
#include <MComboBox>
#include <QStringListModel>

namespace ConnUi {

class WapiSheetPrivate : public QObject
{
    Q_OBJECT

public:
    WapiSheetPrivate(WapiSheet *q, WapiSheet::Type sheetType)
        : QObject(q),
          q_ptr(q),
          type(sheetType),
          edit(0),
          keyType(0),
          mapper(0),
          rootCertificates(0),
          rootCertificate(0),
          userCertificates(0),
          userCertificate(0)
    {
    }

public slots:
    void rootCertificateSelectionChanged(int row)
    {
        WapiSheet *q = q_ptr;
        if (rootCertificate->currentIndex() == 0) {
            q->setAcceptEnabled(false);
        }
        userCertificate->setCurrentIndex(0);
        QModelIndex idIndex = rootCertificates->index(row, WapiCertificateModel::Id);
        QByteArray id = rootCertificates->data(idIndex).toByteArray();
        userCertificates->setUserCertificateFilter(id);
        userCertificate->setCurrentIndex(0);
    }

    void userCertificateSelectionChanged(int row)
    {
        Q_UNUSED(row)
        WapiSheet *q = q_ptr;
        if (userCertificate->currentIndex() == 0 || rootCertificate->currentIndex() == 0) {
            q->setAcceptEnabled(false);
        } else {
            q->setAcceptEnabled(true);
        }
    }

    void wapiKeyTypeChanged(int modelIndex)
    {
        if (edit) {
            edit->clear();
            if (modelIndex == 1) {
                edit->setHexMode();
            } else {
                edit->setAsciiMode();
            }
            edit->setFocus();
        }
    }

    void wapiPskChanged()
    {
        WapiSheet *q = q_ptr;
        const bool empty = edit->text().isEmpty();
        if (empty) {
            q->setAcceptEnabled(false);
        } else {
            q->setAcceptEnabled(true);
        }
    }

public:
    WapiSheet *q_ptr;
    WapiSheet::Type type;
    WapiPresharedKeyTextEdit *edit;
    MComboBox *keyType;
    WapiPskPropertyMapper *mapper;
    WapiCertificateModel *rootCertificates;
    MComboBox *rootCertificate;
    WapiCertificateModel *userCertificates;
    MComboBox *userCertificate;
};

QMap<QString, QVariant> WapiSheet::properties() const
{
    QMap<QString, QVariant> properties;
    if (d_ptr->type == PreSharedKey) {
        properties["wapi_key_type"] = d_ptr->keyType->currentIndex();
        properties["EAP_wpa_preshared_key"] = d_ptr->mapper->value();
    } else {
        int row = d_ptr->rootCertificate->currentIndex();
        QModelIndex index = d_ptr->rootCertificates->index(row, WapiCertificateModel::Id);
        QVariant id = d_ptr->rootCertificates->data(index);
        properties["WAPI_EC_CS_selected_ca_subject_common_name"] = id;
        row = d_ptr->userCertificate->currentIndex();
        index = d_ptr->userCertificates->index(row, WapiCertificateModel::Id);
        id = d_ptr->userCertificates->data(index);
        properties["WAPI_EC_CS_selected_client_subject_common_name"] = id;
    }
    return properties;
}

QList<MWidget *> WapiSheet::configurationWidgets()
{
    QList<MWidget *> widgets;

    ConnectionListItem *item = new ConnectionListItem("ImageCellSecurity", 0);
    item->setTypeImageName("icon-m-common-wlan");
    item->setLabel(ssid());
    item->setSecurityImageName("icon-s-wlan-wpa");
    item->setAcceptedMouseButtons(0);
    widgets.append(item);

    if (d_ptr->type == PreSharedKey) {
        QStringList types;
        types << qtTrId("qtn_conn_wapi_psk_ascii");
        types << qtTrId("qtn_conn_wapi_psk_hex");
        d_ptr->keyType = new MComboBox;
        d_ptr->keyType->setStyleName("CommonComboBox");
        QStringListModel *model = new QStringListModel(types, this);
        d_ptr->keyType->setItemModel(model);
        d_ptr->keyType->setCurrentIndex(0);
        d_ptr->keyType->setTitle(qtTrId("qtn_conn_wapi_psk_type"));
        QObject::connect(d_ptr->keyType, SIGNAL(currentIndexChanged(int)), d_ptr, SLOT(wapiKeyTypeChanged(int)));
        widgets.append(d_ptr->keyType);

        d_ptr->edit = new WapiPresharedKeyTextEdit;
        d_ptr->edit->setStyleName("CommonSingleInputFieldLabeled");
        d_ptr->edit->setObjectName("WapiPskEdit");
        QObject::connect(d_ptr->edit, SIGNAL(textChanged()), d_ptr, SLOT(wapiPskChanged()));
        QObject::connect(d_ptr->edit, SIGNAL(returnPressed()), this, SLOT(accept()));
        SimpleFrame *frame = new SimpleFrame(qtTrId("qtn_conn_wapi_psk"));
        frame->setContent(d_ptr->edit);
        d_ptr->mapper = new WapiPskPropertyMapper(d_ptr->edit);
        widgets.append(frame);
    } else {
        d_ptr->rootCertificates = new WapiCertificateModel(this);
        d_ptr->rootCertificates->setFilter(WapiCertificateModel::RootCertificates);
        d_ptr->rootCertificate = new MComboBox;
        d_ptr->rootCertificate->setStyleName("CommonComboBox");
        d_ptr->rootCertificate->setItemModel(d_ptr->rootCertificates);
        d_ptr->rootCertificate->setTitle(qtTrId("qtn_conn_select_root_cert"));
        d_ptr->rootCertificate->setCurrentIndex(0);
        QObject::connect(d_ptr->rootCertificate, SIGNAL(currentIndexChanged(int)),
                         d_ptr, SLOT(rootCertificateSelectionChanged(int)));
        widgets.append(d_ptr->rootCertificate);

        d_ptr->userCertificates = new WapiCertificateModel(this);
        d_ptr->userCertificates->setFilter(WapiCertificateModel::UserCertificates);
        d_ptr->userCertificate = new MComboBox;
        d_ptr->userCertificate->setStyleName("CommonComboBox");
        d_ptr->userCertificate->setItemModel(d_ptr->userCertificates);
        d_ptr->userCertificate->setTitle(qtTrId("qtn_conn_select_client_cert"));
        d_ptr->userCertificate->setCurrentIndex(0);
        QObject::connect(d_ptr->userCertificate, SIGNAL(currentIndexChanged(int)),
                         d_ptr, SLOT(userCertificateSelectionChanged(int)));
        widgets.append(d_ptr->userCertificate);
    }
    return widgets;
}

void WapiSheet::done(bool accepted)
{
    if (accepted) {
        if (d_ptr->type == PreSharedKey) {
            if (d_ptr->edit->text().size() <= 0) {
                d_ptr->edit->setFocus();
                return;
            }
        }
    }
    SimpleSheet::done(accepted);
}

WapiSheet::WapiSheet(const QString &ssid, WapiSheet::Type type)
    : EasyWlanSheet(ssid),
      d_ptr(new WapiSheetPrivate(this, type))
{
    setStyleName("Inverted");
    createContent();
    setAcceptEnabled(false);
}

WapiSheet::~WapiSheet()
{
}

}

#include "wapisheet.moc"
