#ifndef EASYWLANSHEET_H
#define EASYWLANSHEET_H

#include <QString>
#include "simplesheet.h"

class MWidget;
class QGraphicsWidget;

namespace ConnUi {

class EasyWlanSheetPrivate;

class EasyWlanSheet : public SimpleSheet
{
    Q_OBJECT
    Q_PROPERTY(QString ssid READ ssid)

public:
    explicit EasyWlanSheet(const QString &);
    virtual ~EasyWlanSheet();
    virtual void createContent();
    virtual QList<MWidget *> configurationWidgets();

public:
    void deleteItem(QGraphicsWidget *);
    void addItem(QGraphicsWidget *);
    QString ssid() const;

private:
    EasyWlanSheetPrivate *d_ptr;
};

}

#endif
