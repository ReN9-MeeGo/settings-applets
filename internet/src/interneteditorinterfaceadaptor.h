#ifndef INTERNETEDITORINTERFACEADAPTOR_H
#define INTERNETEDITORINTERFACEADAPTOR_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QDBusAbstractAdaptor>
#include <QString>

namespace ConnUi {

class InternetEditorInterfaceAdaptor : public QDBusAbstractAdaptor
{
    Q_OBJECT

public:
    virtual ~InternetEditorInterfaceAdaptor() {}

public slots:
    void launchEditor(QString iap);

private:
    // members: see notes
};

}

#endif
