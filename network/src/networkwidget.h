#ifndef NETWORKWIDGET_H
#define NETWORKWIDGET_H

#include <DcpWidget>
#include <QString>
#include "simchecker.h"

class DrillDownListItem;
class HeaderWidget;
class InfoWidget;
class MLinearLayoutPolicy;
class NetworkChecker;
class NetworkContainer;
class NetworkDataContainer;
class QDBusInterface;
class QGraphicsWidget;

class NetworkWidget : public DcpWidget    // sizeof 0x50
{
    Q_OBJECT

public:
    explicit NetworkWidget(QGraphicsWidget *parent = 0);
    virtual ~NetworkWidget();

    virtual void retranslateUi();
    virtual bool back();

signals:
    void updateDone();
    void disableChanges(bool disable);

private slots:
    void dataCounterButtonReleased();
    void selectionButtonReleased();
    void updateContainers(SimChecker::Status status);
    void networkStateChanged(bool networkOn);
    void callingChanged(bool calling);
    void setSpinner(bool show);
    void pinQueryDone(bool ok);
    void activateSimPressed();

private:
    void initWidget();
    void showNetworkContainer(bool show);
    void showSimItem(bool show);
    void showInfoWidget(bool show);
    void showDivider(bool show);
    void initDataContainer();
    QString infoText();

    NetworkChecker *m_networkChecker;         // 0x20
    SimChecker *m_simChecker;                 // 0x24
    MLinearLayoutPolicy *m_policy;            // 0x28
    void *m_unused;                           // 0x2c, never written or read
    NetworkContainer *m_networkContainer;     // 0x30
    NetworkDataContainer *m_dataContainer;    // 0x34
    HeaderWidget *m_header;                   // 0x38
    SimChecker::Status m_simStatus;           // 0x3c
    QDBusInterface *m_pinQuery;               // 0x40
    InfoWidget *m_infoWidget;                 // 0x44
    DrillDownListItem *m_simItem;             // 0x48
    QGraphicsWidget *m_divider;               // 0x4c
};

#endif
