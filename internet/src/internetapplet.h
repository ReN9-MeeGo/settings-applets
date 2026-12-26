#ifndef INTERNETAPPLET_H
#define INTERNETAPPLET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <DcpAppletIf>
#include <QObject>
#include <QString>
#include <QVector>

class DcpBrief;
class DcpWidget;
class MAction;

namespace ConnUi {

class InternetApplet : public QObject, public DcpAppletIf    // sizeof 0x48
{
    Q_OBJECT
    Q_INTERFACES(DcpAppletIf)

public:
    InternetApplet();
    virtual ~InternetApplet();
    virtual void init();
    virtual DcpWidget *constructWidget(int);
    virtual QString title() const;
    virtual QVector <MAction *> viewMenuItems();
    virtual DcpBrief *constructBrief(int);

public slots:
    void connectActivated();

private slots:
    void registerDBusService();
    void connectionFinished();
    void connectionError(const QString &);

public:
    void launchEditor(const QString &);    // ?
    void connectionEditorWindow();    // ?
    void newConnectionWindow();    // ?
    void currentInternetAccessPoint();    // ?
    void mainPage();    // ?
    void knownNetworksPage();    // ?
    void dataCounterPage();    // ?

private:
    // members: see notes
};

}

#endif
