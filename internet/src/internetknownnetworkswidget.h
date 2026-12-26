#ifndef INTERNETKNOWNNETWORKSWIDGET_H
#define INTERNETKNOWNNETWORKSWIDGET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <DcpWidget>
#include <QString>

class QGraphicsWidget;

namespace ConnUi {

class InternetApplet;

class InternetKnownNetworksWidget : public DcpWidget    // sizeof 0x44
{
    Q_OBJECT

public:
    InternetKnownNetworksWidget(InternetApplet *, QGraphicsWidget *);
    virtual ~InternetKnownNetworksWidget();
    virtual QString title() const;

protected slots:
    void internetAccessPointSelected();
    void internetAccessPointConnectSelected();
    void internetAccessPointDisconnectSelected();
    void connectionError(const QString &error);
    void editorStartedConnecting();
    void modelUpdated();
    void changeToManualDialogFinished(int result);

public:
    void initWidget();    // ?
    void selectedInternetAccessPoint() const;    // ?

private:
    // members: see notes
};

}

#endif
