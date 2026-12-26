#ifndef EASYWLANDIALOG_H
#define EASYWLANDIALOG_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MDialog>
#include <QString>

class QGraphicsItem;
class QGraphicsWidget;

namespace ConnUi {

class EasyWlanDialog : public MDialog
{
    Q_OBJECT
    Q_PROPERTY(QString ssid READ ssid)

public:
    EasyWlanDialog(const QString &, QGraphicsItem *);
    virtual ~EasyWlanDialog();
    virtual void createContent();    // ?
    virtual void configurationWidgets();    // ?

public:
    void deleteItem(QGraphicsWidget *);    // ?
    void addItem(QGraphicsWidget *);    // ?
    QString ssid() const;

private:
    // members: see notes
};

}

#endif
