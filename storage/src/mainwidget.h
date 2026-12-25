#ifndef MAINWIDGET_H
#define MAINWIDGET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <DcpWidget>

class QGraphicsWidget;

class MainWidget : public DcpWidget    // sizeof 0x28
{
    Q_OBJECT

public:
    explicit MainWidget(QGraphicsWidget *);
    virtual ~MainWidget();

public slots:
    void invokePkgDamager();
    void displayAppDataPage();
    void displayLuserDataPage();

private slots:
    void usbModeChanged();

private:
    // members: see notes
};

#endif
