#ifndef SETTINGSINTERFACE_H
#define SETTINGSINTERFACE_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>
#include <QVariant>

class SettingsInterface : public QObject    // sizeof 0xc
{
    Q_OBJECT

public:
    SettingsInterface();
    virtual ~SettingsInterface();

signals:
    void valueChanged(QString key);

private slots:
    void settingsChanged(QString key);

public:
    void setValue(QString, QVariant);
    void getValue(QString);    // ?

private:
    // members: see notes
};

#endif
