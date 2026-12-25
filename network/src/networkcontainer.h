#ifndef NETWORKCONTAINER_H
#define NETWORKCONTAINER_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <MContainer>

class MWidget;

class NetworkContainer : public MContainer    // sizeof 0x30
{
    Q_OBJECT

public:
    explicit NetworkContainer(MWidget *);
    virtual ~NetworkContainer();
    virtual void retranslateUi();

signals:
    void selectionButtonReleased();
    void manualSelected();
    void disableChanges(bool);

public slots:
    void showModeWidget();
    void updateSelectionWidget();
    void selectionChanged(int);
    void doDisableChanges(bool);

public:
    void refresh();    // ?
    void manualSelectionInUse();    // ?
    void forcedSelection();    // ?
    void setVisible(bool);

private:
    // members: see notes
};

#endif
