#ifndef INETSETTINGSMODEL_P_H
#define INETSETTINGSMODEL_P_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>

namespace ConnUi {

class InetSettingsModelPrivate : public QObject    // sizeof 0x20
{
    Q_OBJECT

public:
    InetSettingsModelPrivate();
    virtual ~InetSettingsModelPrivate();

public slots:
    void valueChanged(const QString &key);
    void internetEnabledChanged(bool enabled);

private:
    // members: see notes
};

}

#endif
