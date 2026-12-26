#ifndef DEVMODEWIDGET_H
#define DEVMODEWIDGET_H

#include <MLabel>
#include <MWidgetController>

class DevModeMain;
class MButton;
class MImageWidget;
class MProgressIndicator;
class MSeparator;
class QGraphicsGridLayout;

//! Switch of the developer mode and the list of installable tool packages.
class DevModeWidget : public MWidgetController    // sizeof 0x48
{
    Q_OBJECT

public:
    explicit DevModeWidget(DevModeMain *main, QGraphicsWidget *parent = 0);
    virtual ~DevModeWidget();
    virtual void retranslateUi();

    void runDetached(QObject *receiver, const char *abortSlot, ...);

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

private:
    friend class MousePressLabel;

    void initWidget();
    void addSwitches();
    void removeSwitches();
    void activateSwitches(bool on);
    void retranslateSwitches();
    void addTainted();
    void checkTainted();
    bool checkNotInProgress();
    void haxMinimumHeight();
    void insertText(const char *prefix, QString text);

    MWidget *unused1;               // 0x1c, never set
    DevModeMain *main;              // 0x20
    MLabel *masterLabel;            // 0x24
    MButton *masterSwitch;          // 0x28
    QGraphicsGridLayout *layout;    // 0x2c
    MWidget *unused2;               // 0x30, never set
    MProgressIndicator *progress;   // 0x34
    QObject *operation;             // 0x38, receiver of the running operation
    QByteArray buffer;              // 0x3c, never used
    MSeparator *separator;          // 0x40, the switches follow it in the layout
    MImageWidget *taintedIcon;      // 0x44
};

//! One tool package: its name, with an install button or a label in the third column.
class MousePressLabel : public MLabel    // sizeof 0x38
{
    Q_OBJECT

public:
    MousePressLabel(const char *package, const char *dependencies, const char *titleId,
                    bool installed, int row, DevModeWidget *widget);
    virtual ~MousePressLabel();
    virtual void mousePressEvent(QGraphicsSceneMouseEvent *event);

    void installComplete();

private slots:
    void itemButtonPressed(bool);
    void itemButtonNotificationClosed();
    void installAborted();

private:
    friend class DevModeWidget;

    char *package;          // 0x1c
    char *dependencies;     // 0x20, separated by commas
    char *titleId;          // 0x24
    bool installed;         // 0x28
    int row;                // 0x2c
    MWidget *item;          // 0x30, install button or label
    DevModeWidget *widget;  // 0x34
};

#endif
