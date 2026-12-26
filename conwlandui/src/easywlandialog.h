#ifndef EASYWLANDIALOG_H
#define EASYWLANDIALOG_H

#include <MDialog>
#include <QList>
#include <QString>

class QGraphicsItem;
class MWidget;
class QGraphicsWidget;

namespace ConnUi {

class EasyWlanDialogPrivate;

class EasyWlanDialog : public MDialog
{
    Q_OBJECT
    Q_PROPERTY(QString ssid READ ssid)

public:
    EasyWlanDialog(const QString &, QGraphicsItem *);
    virtual ~EasyWlanDialog();
    virtual void createContent();
    virtual QList<MWidget *> configurationWidgets();

public:
    void deleteItem(QGraphicsWidget *);
    void addItem(QGraphicsWidget *);
    QString ssid() const;

private:
    EasyWlanDialogPrivate *d_ptr;
};

}

#endif
