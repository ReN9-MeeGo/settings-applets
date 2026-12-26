#ifndef MAINWIDGET_H
#define MAINWIDGET_H

#include <DcpWidget>

class StorageData;
class SumWidget;

//! Main page of the storage applet.
class MainWidget : public DcpWidget    // sizeof 0x28
{
    Q_OBJECT

public:
    explicit MainWidget(QGraphicsWidget *parent = 0);
    virtual ~MainWidget();

public slots:
    void invokePkgDamager();
    void displayAppDataPage();
    void displayLuserDataPage();

private slots:
    void usbModeChanged();

private:
    SumWidget *sum;             // 0x20
    StorageData *userData;      // 0x24
};

#endif
