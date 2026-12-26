#include "mainview.h"
#include "businesslogic.h"
#include "drilldownitem.h"
#include "infoitem.h"
#include "regionconf.h"
#include "regionmodel.h"
#include "textid.h"
#include "titlewidget.h"
#include "widgetlist.h"
#include <MComboBox>
#include <MSeparator>
#include <QGraphicsLinearLayout>
#include <QTimer>

static const double exampleNumber = 1234.56;

MainView::MainView(QGraphicsWidget *parent) :
    DcpStylableWidget(parent),
    regionModel(0)
{
    initWidget();
    QTimer::singleShot(400, this, SLOT(createRegionModel()));
}

void MainView::initWidget()
{
    QGraphicsLinearLayout *layout = new QGraphicsLinearLayout(Qt::Vertical);
    layout->setSpacing(0);
    layout->setContentsMargins(0, 0, 0, 0);
    setLayout(layout);

    TitleWidget *title = new TitleWidget(qtTrId(TextId::AppletTitle));
    layout->addItem(title);

    MSeparator *divider = new MSeparator(0, Qt::Horizontal);
    divider->setContentsMargins(0, 0, 0, 0);
    divider->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    divider->setStyleName("CommonHeaderDividerInverted");
    layout->addItem(divider);

    settingList = new WidgetList;
    settingList->setLayoutMargins(0, 0, 0, 0);
    settingList->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    layout->addItem(settingList);

    infoList = new WidgetList;
    infoList->setStyleName("CommonTextFrameInverted");
    infoList->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    infoList->setLayoutMargins(0, 0, 0, 0);
    layout->addItem(infoList);

    regionCItem = new DrillDownItem;
    regionCItem->setObjectName("RegionCItem");
    settingList->addWidget(regionCItem);
    connect(regionCItem, SIGNAL(clicked()), this, SLOT(regionCItemClickedSlot()));

    numberCBox = new MComboBox;
    numberCBox->setObjectName("NumberCBox");
    numberCBox->setStyleName("CommonComboBoxInverted");

    dateInfoItem = new InfoItem("DateInfoItem");
    infoList->addWidget(dateInfoItem);
    timeInfoItem = new InfoItem("TimeInfoItem");
    infoList->addWidget(timeInfoItem);
    numberInfoItem = new InfoItem("NumberInfoItem");
    infoList->addWidget(numberInfoItem);
    currencyInfoItem = new InfoItem("CurrencyInfoItem");
    infoList->addWidget(currencyInfoItem);
    layout->addStretch();

    refreshNumberFormatCBox();
    connect(numberCBox, SIGNAL(activated(int)), this, SLOT(numberCBoxActivatedSlot(int)));

    BusinessLogic *logic = BusinessLogic::instance();
    connect(logic, SIGNAL(regionChanged()), this, SLOT(regionChangedSlot()));
    connect(logic, SIGNAL(settingsChanged()), this, SLOT(settingsChangedSlot()));

    retranslateUi();
    regionChangedSlot();
}

void MainView::settingsChangedSlot()
{
    lcTimeChangedSlot();
    lcNumericChangedSlot();
    lcMonetaryChangedSlot();
    lcCollateChangedSlot();
    refreshNumberFormatCBox();
}

void MainView::retranslateUi()
{
    BusinessLogic *logic = BusinessLogic::instance();
    regionCItem->setTitle(qtTrId(TextId::SelectRegion));
    QTimer::singleShot(0, this, SLOT(refreshRegionButton()));
    numberCBox->setTitle(qtTrId(TextId::SelectNumber));
    refreshNumberFormatCBox();
    dateInfoItem->setTitle(qtTrId(TextId::DateTitle));
    dateInfoItem->setContent(logic->dateExample());
    timeInfoItem->setTitle(qtTrId(TextId::TimeTitle));
    timeInfoItem->setContent(logic->timeExample());
    numberInfoItem->setTitle(qtTrId(TextId::NumberTitle));
    numberInfoItem->setContent(logic->numberExample(exampleNumber));
    currencyInfoItem->setTitle(qtTrId(TextId::CurrencyTitle));
    currencyInfoItem->setContent(logic->currencyExample(exampleNumber));
}

void MainView::refreshNumberFormatCBox()
{
    BusinessLogic *logic = BusinessLogic::instance();
    numberCBox->clear();
    numberCBox->addItems(logic->getNumberFormatEndonymList());
    if (logic->getLcNumeric().left(2) == "ar") {
        numberCBox->setCurrentIndex(1);
    } else {
        numberCBox->setCurrentIndex(0);
    }
}

void MainView::refreshRegionButton()
{
    regionCItem->setSubtitle(regionName());
}

QString MainView::regionName()
{
    QString region = BusinessLogic::instance()->getRegion();
    if (regionModel) {
        return regionModel->getRegionName(region);
    } else {
        RegionConf conf;
        QString name = conf.fastRegionName(region);
        return name;
    }
}

void MainView::regionChangedSlot()
{
    BusinessLogic *logic = BusinessLogic::instance();
    QTimer::singleShot(0, this, SLOT(refreshRegionButton()));
    if (logic->getRegion().left(2) == "ar") {
        settingList->addWidget(numberCBox);
    } else {
        settingList->removeWidget(numberCBox);
    }
}

void MainView::lcTimeChangedSlot()
{
    BusinessLogic *logic = BusinessLogic::instance();
    dateInfoItem->setContent(logic->dateExample());
    timeInfoItem->setContent(logic->timeExample());
}

void MainView::lcNumericChangedSlot()
{
    BusinessLogic *logic = BusinessLogic::instance();
    numberInfoItem->setContent(logic->numberExample(exampleNumber));
}

void MainView::lcMonetaryChangedSlot()
{
    BusinessLogic *logic = BusinessLogic::instance();
    currencyInfoItem->setContent(logic->currencyExample(exampleNumber));
}

MainView::~MainView()
{
}

void MainView::createRegionModel()
{
    regionModel = RegionModel::instance();
}

void MainView::regionCItemClickedSlot()
{
    emit refererToChangeWidget(View::Main);
    changeWidget(View::Region);
}

void MainView::numberCBoxActivatedSlot(int index)
{
    if (index >= 0) {
        BusinessLogic::instance()->setNumberFormat(index ? BusinessLogic::Arabic : BusinessLogic::Latin);
    }
}

QString MainView::title() const
{
    return qtTrId(TextId::AppletTitle);
}

void MainView::lcCollateChangedSlot()
{
}

bool MainView::pagePans() const
{
    return false;
}
