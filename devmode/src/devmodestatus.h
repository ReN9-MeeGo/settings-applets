#ifndef DEVMODESTATUS_H
#define DEVMODESTATUS_H

#include <MGConfItem>
#include <QObject>

//! State of the developer mode, stored in GConf.
class DevModeStatus : public QObject    // sizeof 0x14
{
    Q_OBJECT

public:
    DevModeStatus();

    static DevModeStatus &instance();
    bool getStatus();
    void setStatus(bool enabled);

signals:
    void devmodeChanged();
    void settingsChanged();

private slots:
    void devmodeChangedSlot();

private:
    MGConfItem item;    // 0x8
};

#endif
