#ifndef NETWORKWIDGET_H
#define NETWORKWIDGET_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <DcpWidget>
#include "simchecker.h"

class QGraphicsWidget;

class NetworkWidget : public DcpWidget    // sizeof 0x50
{
    Q_OBJECT

public:
    explicit NetworkWidget(QGraphicsWidget *);
    virtual ~NetworkWidget();
    virtual void retranslateUi();
    virtual bool back();

signals:
    void updateDone();
    void disableChanges(bool disable);

private slots:
    void dataCounterButtonReleased();
    void selectionButtonReleased();
    void updateContainers(SimChecker::Status);
    void networkStateChanged(bool networkOn);
    void callingChanged(bool calling);
    void setSpinner(bool show);
    void pinQueryDone(bool ok);
    void activateSimPressed();

public:
    void initWidget();    // ?
    void showNetworkContainer(bool);    // ?
    void showSimItem(bool);    // ?
    void showInfoWidget(bool);    // ?
    void showDivider(bool);    // ?
    void initDataContainer();    // ?
    void infoText();    // ?

private:
    // members: see notes
};

#endif
