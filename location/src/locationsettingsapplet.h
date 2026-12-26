#ifndef LOCATIONSETTINGSAPPLET_H
#define LOCATIONSETTINGSAPPLET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <DcpAppletIf>
#include <QObject>
#include <QPointer>
#include <QString>
#include <QVector>

class DcpBrief;
class DcpStylableWidget;
class MAction;

class LocationSettingsApplet : public QObject, public DcpAppletIf
{
    Q_OBJECT
    Q_INTERFACES(DcpAppletIf)

public:
    virtual ~LocationSettingsApplet() {}
    virtual void init();
    virtual DcpStylableWidget *constructStylableWidget(int);
    virtual void pageMain();    // ?
    virtual QString title() const;
    virtual QVector <MAction *> viewMenuItems();
    virtual DcpBrief *constructBrief(int);

private slots:
    void activate();

private:
    QPointer<QObject> member_c;    // 0xc, real type unknown
    // members: see notes
};

#endif
