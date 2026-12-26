#ifndef INTERNETEDITORSHEET_H
#define INTERNETEDITORSHEET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include "simplesheet.h"

namespace ConnUi {

class InternetAccessPoint;
class InternetAccessPointEditorInterface;

class InternetEditorSheet : public SimpleSheet    // sizeof 0x44
{
    Q_OBJECT

public:
    InternetEditorSheet(InternetAccessPoint, InternetAccessPointEditorInterface *);
    virtual ~InternetEditorSheet();
    virtual void accept();    // ?
    virtual void reject();    // ?

signals:
    void connecting();

private slots:
    void forgetActivated();
    void advancedSettingsActivated();
    void connecting(const InternetAccessPoint &iap);
    void connected(const InternetAccessPoint &iap);
    void disconnecting(const InternetAccessPoint &iap);
    void changeToManualDialogFinished(int result);

public:
    void setEditor(InternetAccessPointEditorInterface *);
    void setInternetAccessPoint(const InternetAccessPoint &);
    void initWidget();    // ?

private:
    // members: see notes
};

}

#endif
