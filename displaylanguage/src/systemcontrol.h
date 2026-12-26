#ifndef SYSTEMCONTROL_H
#define SYSTEMCONTROL_H

#include <QObject>

//! Restarts the device after a change of the language.
class SystemControl : public QObject    // sizeof 0x8
{
    Q_OBJECT

public:
    explicit SystemControl(QObject *parent = 0);
    virtual ~SystemControl();

    static bool needToRebootAfterLanguageChange();
    bool isUsbConnected();

public slots:
    void reboot();

private slots:
    void turnOffScreen();
};

#endif
