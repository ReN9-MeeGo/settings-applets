#ifndef STORAGEAPPLET_H
#define STORAGEAPPLET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <DcpAppletIf>
#include <QObject>
#include <QString>
#include <QVector>

class DcpWidget;
class MAction;

class StorageApplet : public QObject, public DcpAppletIf
{
    Q_OBJECT
    Q_INTERFACES(DcpAppletIf)

public:
    virtual ~StorageApplet() {}
    virtual void init();
    virtual DcpWidget *constructWidget(int);
    virtual QString title() const;
    virtual QVector <MAction *> viewMenuItems();

private slots:
    void createModel();

public:
    void model();    // ?

private:
    // members: see notes
};

#endif
