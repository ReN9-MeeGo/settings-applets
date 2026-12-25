#ifndef SELECTIONMODEWIDGET_H
#define SELECTIONMODEWIDGET_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <MWidgetController>

class MButton;
class QGraphicsItem;

class SelectionModeWidget : public MWidgetController    // sizeof 0x2c
{
    Q_OBJECT

public:
    explicit SelectionModeWidget(QGraphicsItem *);
    virtual ~SelectionModeWidget();
    virtual void retranslateUi();

signals:
    void manualSelected();
    void automaticSelected();

public slots:
    void disableManualSelection(bool disable);

private slots:
    void doButtonSelected(MButton *);
    void doModeChanged(int mode);

public:
    void refresh();    // ?
    void manualMode();    // ?
    void forcedMode();    // ?
    void forcedMode(int);    // ?

private:
    // members: see notes
};

#endif
