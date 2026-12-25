#ifndef SYSTEMCONTROL_H
#define SYSTEMCONTROL_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <QObject>

class SystemControl : public QObject
{
    Q_OBJECT

public:
    explicit SystemControl(QObject *);
    virtual ~SystemControl();

public slots:
    void reboot();

private slots:
    void turnOffScreen();

public:
    void isUsbConnected();    // ?
    void needToRebootAfterLanguageChange();    // ?

private:
    // members: see notes
};

#endif
