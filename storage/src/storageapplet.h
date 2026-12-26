#ifndef STORAGEAPPLET_H
#define STORAGEAPPLET_H

#include "appdatalist.h"
#include <DcpAppletIf>
#include <QObject>

class StorageApplet : public QObject, public DcpAppletIf    // sizeof 0x10
{
    Q_OBJECT
    Q_INTERFACES(DcpAppletIf)

public:
    virtual void init();
    virtual DcpWidget *constructWidget(int widgetId);
    virtual QString title() const;
    virtual QVector<MAction *> viewMenuItems();

private slots:
    void createModel();

private:
    AppDataList::Model *model();

    AppDataList::Model *m_model;    // 0xc
};

#endif
