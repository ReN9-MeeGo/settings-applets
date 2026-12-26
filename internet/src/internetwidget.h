#ifndef INTERNETWIDGET_H
#define INTERNETWIDGET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <DcpWidget>
#include <QString>

class QGraphicsWidget;

namespace ConnUi {

class InternetAccessPoint;
class InternetApplet;

class InternetWidget : public DcpWidget    // sizeof 0x38
{
    Q_OBJECT

public:
    InternetWidget(InternetApplet *, QGraphicsWidget *);
    virtual ~InternetWidget();
    virtual QString title() const;

protected slots:
    void disconnected(const InternetAccessPoint &iap);
    void connected(const InternetAccessPoint &iap);
    void openKnownNetworks();
    void openCreateNewConnection();
    void openSelectConnectionDialog();
    void openDataCounters();
    void connectButtonClicked();
    void changeToManualDialogFinished(int result);

public:
    void initWidget();    // ?

private:
    // members: see notes
};

}

#endif
