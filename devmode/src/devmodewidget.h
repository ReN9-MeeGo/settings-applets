#ifndef DEVMODEWIDGET_H
#define DEVMODEWIDGET_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <MLabel>
#include <MWidgetController>
#include <QObject>
#include <QString>

class DevModeMain;
class QGraphicsSceneMouseEvent;
class QGraphicsWidget;

class DevModeWidget : public MWidgetController    // sizeof 0x48
{
    Q_OBJECT

public:
    DevModeWidget(DevModeMain *, QGraphicsWidget *);
    virtual ~DevModeWidget();
    virtual void retranslateUi();

signals:
    void operationAborted();

private slots:
    void devmodeSwitchToggled(bool);
    void masterSwitchNotificationClosed();
    void dbusDevmodeSignal(QString type, QString text);
    void dbusOperationProgress(QString op, QString fn, QString ve, int percentage);
    void dbusOperationComplete(QString op, QString fn, QString ve, QString msg, bool status);
    void enableAborted();
    void disableAborted();

public:
    void initWidget();    // ?
    void addSwitches();    // ?
    void checkTainted();    // ?
    void removeSwitches();    // ?
    void addTainted();    // ?
    void retranslateSwitches();    // ?
    void checkNotInProgress();    // ?
    void runDetached(QObject *, const char *, ...);    // ?
    void haxMinimumHeight();    // ?
    void activateSwitches(bool);    // ?
    void insertText(const char *, QString);    // ?

private:
    // members: see notes
};

class MousePressLabel : public MLabel    // sizeof 0x38
{
    Q_OBJECT

public:
    MousePressLabel(const char *, const char *, const char *, bool, int, DevModeWidget *);
    virtual ~MousePressLabel();
    virtual void mousePressEvent(QGraphicsSceneMouseEvent *);

private slots:
    void itemButtonPressed(bool);
    void itemButtonNotificationClosed();
    void installAborted();

public:
    void installComplete();    // ?

private:
    // members: see notes
};

#endif
