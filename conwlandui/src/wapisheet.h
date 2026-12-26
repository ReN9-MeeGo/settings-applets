#ifndef WAPISHEET_H
#define WAPISHEET_H

#include <QVariant>
#include "easywlansheet.h"

namespace ConnUi {

class WapiSheetPrivate;

class WapiSheet : public EasyWlanSheet
{
    Q_OBJECT
    Q_ENUMS(Type)

public:
    enum Type { PreSharedKey = 0, Certificate = 1 };

public:
    WapiSheet(const QString &ssid, WapiSheet::Type type);
    virtual ~WapiSheet();
    virtual void done(bool accepted);
    virtual QList<MWidget *> configurationWidgets();

public:
    QMap<QString, QVariant> properties() const;

private:
    WapiSheetPrivate *d_ptr;    // 0x24
};

}

#endif
