#ifndef MAINVIEW_H
#define MAINVIEW_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <DcpStylableWidget>
#include <QString>
#include "viewid.h"

class QGraphicsWidget;

class MainView : public DcpStylableWidget    // sizeof 0x44
{
    Q_OBJECT

public:
    explicit MainView(QGraphicsWidget *);
    virtual ~MainView();
    virtual void retranslateUi();
    virtual bool pagePans() const;
    virtual QString title() const;

signals:
    void refererToChangeWidget(View::Id);

protected slots:
    void regionCItemClickedSlot();
    void numberCBoxActivatedSlot(int index);
    void regionChangedSlot();
    void settingsChangedSlot();
    void lcTimeChangedSlot();
    void lcCollateChangedSlot();
    void lcNumericChangedSlot();
    void lcMonetaryChangedSlot();

private slots:
    void createRegionModel();
    void refreshRegionButton();

public:
    void initWidget();    // ?
    void refreshNumberFormatCBox();    // ?
    void regionName();    // ?

private:
    // members: see notes
};

#endif
