#ifndef SETTINGSAPPLET_H
#define SETTINGSAPPLET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <DcpAppletIf>
#include <QObject>

class SettingsApplet : public QObject, public DcpAppletIf
{
    Q_OBJECT
    Q_INTERFACES(DcpAppletIf)

public:
    virtual ~SettingsApplet();

private:
    // members: see notes
};

#endif
