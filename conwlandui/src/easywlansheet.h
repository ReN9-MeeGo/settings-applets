#ifndef EASYWLANSHEET_H
#define EASYWLANSHEET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QString>
#include "simplesheet.h"

class QGraphicsWidget;

namespace ConnUi {

class EasyWlanSheet : public SimpleSheet
{
    Q_OBJECT
    Q_PROPERTY(QString ssid READ ssid)

public:
    explicit EasyWlanSheet(const QString &);
    virtual ~EasyWlanSheet();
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
