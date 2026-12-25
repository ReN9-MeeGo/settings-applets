#ifndef DEVMODESTATUS_H
#define DEVMODESTATUS_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <QObject>

class DevModeStatus : public QObject
{
    Q_OBJECT

public:
    DevModeStatus();
    virtual ~DevModeStatus();

signals:
    void devmodeChanged();
    void settingsChanged();

private slots:
    void devmodeChangedSlot();

public:
    void instance();    // ?
    void getStatus();    // ?
    void setStatus(bool);

private:
    // members: see notes
};

#endif
