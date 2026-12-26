#ifndef WAPISHEET_H
#define WAPISHEET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>
#include "easywlansheet.h"

namespace ConnUi {

class WapiSheetPrivate : public QObject
{
    Q_OBJECT

public:
    virtual ~WapiSheetPrivate();

public slots:
    void rootCertificateSelectionChanged(int row);
    void userCertificateSelectionChanged(int row);
    void wapiKeyTypeChanged(int modelIndex);
    void wapiPskChanged();

private:
    // members: see notes
};

class WapiSheet : public EasyWlanSheet
{
    Q_OBJECT
    // moc: enum Type { PreSharedKey = 0, Certificate = 1 }

public:
    enum Type { Type_0 };    // values unknown

public:
    WapiSheet(const QString &, WapiSheet::Type);
    virtual ~WapiSheet();
    virtual void done(bool);    // ?
    virtual void configurationWidgets();    // ?

public:
    void properties() const;    // ?

private:
    // members: see notes
};

}

#endif
