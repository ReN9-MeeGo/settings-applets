#include "storageapplet.h"
#include "appdatalistmodel.h"
#include "appdatapage.h"
#include "mainwidget.h"
#include "userdatapage.h"
#include <MAction>
#include <QTimer>
#include <QtPlugin>

QVector<MAction *> StorageApplet::viewMenuItems()
{
    static QVector<MAction *> items(0);
    return items;
}

Q_EXPORT_PLUGIN2(storageapplet, StorageApplet)

DcpWidget *StorageApplet::constructWidget(int widgetId)
{
    switch (widgetId) {
    case 1:
        return new AppDataPage(model());
    case 2:
        return new UserDataPage;
    default:
        QTimer::singleShot(400, this, SLOT(createModel()));
        return new MainWidget;
    }
}

void StorageApplet::createModel()
{
    model();
}

AppDataList::Model *StorageApplet::model()
{
    if (!m_model) {
        m_model = new AppDataList::Model(this);
    }
    return m_model;
}

QString StorageApplet::title() const
{
    return qtTrId("qtn_memu_appname");
}

void StorageApplet::init()
{
    m_model = 0;
}
