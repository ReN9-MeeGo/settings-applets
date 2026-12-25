#ifndef SELECTIONMODEWIDGET_H
#define SELECTIONMODEWIDGET_H

#include <CellularQt/NetworkRegistration>
#include <MWidgetController>

using namespace Cellular;

class MButton;
class QGraphicsItem;

// automatic and manual buttons
class SelectionModeWidget : public MWidgetController    // sizeof 0x2c
{
    Q_OBJECT

public:
    explicit SelectionModeWidget(QGraphicsItem *parent);
    virtual ~SelectionModeWidget();

    virtual void retranslateUi();
    bool manualMode();

signals:
    void manualSelected();
    void automaticSelected();

public slots:
    void disableManualSelection(bool disable);

private slots:
    void doButtonSelected(MButton *button);
    void doModeChanged(int mode);

private:
    void refresh();
    bool forcedMode();
    bool forcedMode(int mode);

    NetworkRegistration *m_registration;    // 0x1c
    MButton *m_automaticButton;             // 0x20
    MButton *m_manualButton;                // 0x24
    bool m_manualDisabled;                  // 0x28
};

#endif
