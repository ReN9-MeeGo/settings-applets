#ifndef WPAEAPSHEET_H
#define WPAEAPSHEET_H

#include <QMap>
#include <QString>
#include <QVariant>
#include "easywlansheet.h"

namespace ConnUi {

class WpaEapSheetPrivate;

class WpaEapSheet : public EasyWlanSheet
{
    Q_OBJECT

public:
    explicit WpaEapSheet(const QString &ssid);
    virtual ~WpaEapSheet();
    virtual QList<MWidget *> configurationWidgets();

public:
    QMap<QString, QVariant> properties() const;

private:
    WpaEapSheetPrivate *d_ptr;    // 0x24
};

}

#endif
