#ifndef INTERNETEDITORINTERFACEADAPTOR_H
#define INTERNETEDITORINTERFACEADAPTOR_H

#include "internetapplet.h"
#include <QDBusAbstractAdaptor>
#include <QString>

namespace ConnUi {

class InternetEditorInterfaceAdaptor : public QDBusAbstractAdaptor
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "com.nokia.internetsettings")

public:
    explicit InternetEditorInterfaceAdaptor(InternetApplet *applet) : QDBusAbstractAdaptor(applet), applet(applet) {}
    virtual ~InternetEditorInterfaceAdaptor() {}

public slots:
    void launchEditor(const QString &iap) { applet->launchEditor(iap); }

private:
    InternetApplet *applet;    // 0x8
};

}

#endif
