#ifndef MAINVIEW_H
#define MAINVIEW_H

#include "viewid.h"
#include <DcpStylableWidget>

class DrillDownItem;
class InfoItem;
class MComboBox;
class RegionModel;
class WidgetList;

//! Main page of the region format applet.
class MainView : public DcpStylableWidget    // sizeof 0x44
{
    Q_OBJECT

public:
    explicit MainView(QGraphicsWidget *parent = 0);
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

private:
    void initWidget();
    void refreshNumberFormatCBox();
    QString regionName();

    WidgetList *settingList;        // 0x20
    WidgetList *infoList;           // 0x24
    DrillDownItem *regionCItem;     // 0x28
    MComboBox *numberCBox;          // 0x2c
    InfoItem *dateInfoItem;         // 0x30
    InfoItem *timeInfoItem;         // 0x34
    InfoItem *numberInfoItem;       // 0x38
    InfoItem *currencyInfoItem;     // 0x3c
    RegionModel *regionModel;       // 0x40
};

#endif
