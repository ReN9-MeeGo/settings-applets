#ifndef SETTINGSINTERFACE_H
#define SETTINGSINTERFACE_H

#include <QObject>
#include <QString>
#include <QVariant>

class QDBusInterface;

// The settings of positioningd, over D-Bus.
class SettingsInterface : public QObject    // sizeof 0xc
{
    Q_OBJECT

public:
    SettingsInterface();
    virtual ~SettingsInterface();

    bool setValue(QString key, QVariant value);
    QVariant getValue(QString key);

    static const QString dbusService;
    static const QString dbusPath;
    static const QString dbusIface;

signals:
    void valueChanged(QString key);

private slots:
    void settingsChanged(QString key);

private:
    QDBusInterface *m_interface;    // 0x8
};

#endif
