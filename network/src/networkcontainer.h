#ifndef NETWORKCONTAINER_H
#define NETWORKCONTAINER_H

#include <CellularQt/NetworkRegistration>
#include <MContainer>
#include <QPointer>

using namespace Cellular;

class MLinearLayoutPolicy;
class MWidget;
class NetworkModeHandler;
class QGraphicsWidget;

// network mode, operator selection and cell info
class NetworkContainer : public MContainer    // sizeof 0x30
{
    Q_OBJECT

public:
    explicit NetworkContainer(MWidget *parent);
    virtual ~NetworkContainer();

    virtual void retranslateUi();
    void refresh();
    void setVisible(bool visible);

signals:
    void selectionButtonReleased();
    void manualSelected();
    void disableChanges(bool disable);

public slots:
    void showModeWidget();
    void updateSelectionWidget();
    void selectionChanged(int mode);
    void doDisableChanges(bool disable);

private:
    bool manualSelectionInUse();
    bool forcedSelection();

    NetworkModeHandler *m_modeHandler;       // 0x1c
    QPointer<QGraphicsWidget> m_modeWidget;  // 0x20
    QGraphicsWidget *m_selectionItem;        // 0x24
    MLinearLayoutPolicy *m_policy;           // 0x28
    NetworkRegistration *m_registration;     // 0x2c
};

#endif
