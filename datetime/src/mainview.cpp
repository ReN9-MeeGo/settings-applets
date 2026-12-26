#include "mainview.h"
#include "autosyncbutton.h"
#include "dateview.h"
#include "drilllistitem.h"
#include "settings.h"
#include "textid.h"
#include "timezonemodel.h"
#include "titlewidget.h"
#include <MComboBox>
#include <MLocale>
#include <MSeparator>
#include <QGraphicsLinearLayout>
#include <QTimer>

void MainView::retranslateUi()
{
    updateTimeText();
    updateDateText();
    updateTimeZoneText();
    updateTimeFormatText();
    updateClockTypeText();
}

void MainView::mlocaleSettingsChanged()
{
    qDebug("mlocale settings changed");
    datetimeSettingsChangedSlot();
}

void MainView::datetimeSettingsChangedSlot()
{
    datetimeChangedSlot();
    updateTimeZoneText();
    updateTimeFormatText();
    updateAutoUpdateSwitch();
}

void MainView::updateTimeZoneText()
{
    QString timezone = Settings::instance()->getTimezone();
    QString text("");
    if (!timezone.isEmpty()) {
        text = TimeZoneModel::instance()->timeZoneSubtitle(timezone);
        if (text.isEmpty()) {
            text = TimeZoneModel::instance()->toGmt(timezone);
        }
    } else {
        text = "(unset)";
    }
    setupItem(timeZoneButton, qtTrId(QtnCommSettingsTimeZone), text);
}

void MainView::finishMainView()
{
    if (isViewCreated()) {
        return;
    }
    updateTimeText();
    updateDateText();
    updateTimeFormatText();
    updateClockTypeText();
    updateAutoUpdateSwitch();
    setupItem(timeZoneButton, qtTrId(QtnCommSettingsTimeZone), "");
    QTimer::singleShot(200, this, SLOT(updateTimeZoneText()));
    viewCreated = true;
}

MainView::MainView(QGraphicsWidget *parent) :
    DcpStylableWidget(parent),
    viewCreated(false)
{
    initWidget();
    QTimer::singleShot(0, this, SLOT(finishMainView()));
}

MainView::~MainView()
{
}

void MainView::initWidget()
{
    setObjectName("DcpDateTimeAppletMainView");
    QGraphicsLinearLayout *layout = new QGraphicsLinearLayout(Qt::Vertical);
    layout->setSpacing(0);
    layout->setContentsMargins(0, 0, 0, 0);

    TitleWidget *title = new TitleWidget(qtTrId(QtnDateTimeTitle));
    layout->addItem(title);

    MSeparator *headerSeparator = new MSeparator;
    headerSeparator->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    headerSeparator->setStyleName("CommonHeaderDividerInverted");
    layout->addItem(headerSeparator);

    autoSyncButton = new AutoSyncButton;
    autoSyncButton->setObjectName("m_AutoSyncButton");
    autoSyncButton->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Minimum);
    layout->addItem(autoSyncButton);

    MSeparator *itemSeparator = new MSeparator;
    itemSeparator->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    itemSeparator->setStyleName("CommonItemDividerInverted");
    layout->addItem(itemSeparator);

    timeButton = new DrillListItem;
    timeButton->setObjectName("m_TimeButton");
    layout->addItem(timeButton);

    // The texts are set in updateTimeFormatText() and updateClockTypeText()
    timeFormatCBox = new MComboBox;
    timeFormatCBox->setObjectName("m_TimeFormatCBox");
    timeFormatCBox->setStyleName("CommonComboBoxInverted");
    timeFormatCBox->addItem("first placeholder");
    timeFormatCBox->addItem("second placeholder");
    layout->addItem(timeFormatCBox);

    clockTypeCBox = new MComboBox;
    clockTypeCBox->setObjectName("m_ClockTypeCBox");
    clockTypeCBox->setStyleName("CommonComboBoxInverted");
    clockTypeCBox->addItem("first placeholder");
    clockTypeCBox->addItem("second placeholder");
    layout->addItem(clockTypeCBox);

    dateButton = new DrillListItem;
    dateButton->setObjectName("m_DateButton");
    layout->addItem(dateButton);

    timeZoneButton = new DrillListItem;
    timeZoneButton->setObjectName("m_TimeZoneButton");
    layout->addItem(timeZoneButton);

    layout->addStretch();
    setLayout(layout);

    locale = MLocale::createSystemMLocale();
    locale->connectSettings();
    connect(locale, SIGNAL(settingsChanged()), this, SLOT(mlocaleSettingsChanged()));
    connect(timeButton, SIGNAL(clicked()), this, SLOT(showTimeView()));
    connect(dateButton, SIGNAL(clicked()), this, SLOT(showDateView()));
    connect(timeFormatCBox, SIGNAL(activated(int)), this, SLOT(timeFormatCBoxActivatedSlot(int)));
    connect(clockTypeCBox, SIGNAL(activated(int)), this, SLOT(clockTypeCBoxActivatedSlot(int)));
    connect(timeZoneButton, SIGNAL(clicked()), this, SLOT(showTimeZoneView()));
    Settings *settings = Settings::instance();
    connect(settings, SIGNAL(timeChanged()), this, SLOT(updateTimeText()));
    connect(settings, SIGNAL(dateChanged()), this, SLOT(updateDateText()));
    connect(settings, SIGNAL(datetimeChanged()), this, SLOT(datetimeChangedSlot()));
    connect(settings, SIGNAL(datetimeSettingsChanged()), this, SLOT(datetimeSettingsChangedSlot()));
}

void MainView::datetimeChangedSlot()
{
    updateTimeText();
    updateDateText();
}

void MainView::timeFormatCBoxActivatedSlot(int idx)
{
    Settings::instance()->setTimeFormat(idx == 0 ? TimeFormat12 : TimeFormat24);
    updateTimeText();
}

void MainView::updateTimeText()
{
    QDateTime now = QDateTime::currentDateTime();
    QString text = locale->formatDateTime(now, MLocale::DateNone, MLocale::TimeShort);
    setupItem(timeButton, qtTrId(QtnCommSettingsTime), text);
}

void MainView::updateDateText()
{
    QDateTime now = QDateTime::currentDateTime();
    QString text = locale->formatDateTime(now, MLocale::DateFull, MLocale::TimeNone);
    if (text.length() > 0) {
        text.replace(0, 1, text[0].toUpper());
    }
    setupItem(dateButton, qtTrId(QtnCommSettingsDate), text);
}

void MainView::updateTimeFormatText()
{
    QString text;
    timeFormatCBox->setTitle(qtTrId(QtnDateTimeFormat));
    text = qtTrId(QtnCommTimeFormat12);
    text.replace(QString("%L1"), locale->formatNumber(12));
    timeFormatCBox->setItemText(0, text);
    text = qtTrId(QtnCommTimeFormat24);
    text.replace(QString("%L1"), locale->formatNumber(24));
    timeFormatCBox->setItemText(1, text);

    switch (Settings::instance()->getEffectiveTimeFormat()) {
    case TimeFormat12:
        timeFormatCBox->setCurrentIndex(0);
        break;
    case TimeFormat24:
        timeFormatCBox->setCurrentIndex(1);
        break;
    default:
        timeFormatCBox->setCurrentIndex(-1);
        break;
    }
}

void MainView::updateClockTypeText()
{
    clockTypeCBox->setTitle(qtTrId(QtnDateClockType));
    clockTypeCBox->setItemText(0, qtTrId(QtnDateClockTypeAnalog));
    clockTypeCBox->setItemText(1, qtTrId(QtnDateClockTypeDigital));

    switch (Settings::instance()->getClockType()) {
    case ClockTypeAnalog:
        clockTypeCBox->setCurrentIndex(0);
        break;
    case ClockTypeDigital:
        clockTypeCBox->setCurrentIndex(1);
        break;
    default:
        clockTypeCBox->setCurrentIndex(-1);
        break;
    }
}

bool MainView::back()
{
    bool result = DcpStylableWidget::back();
    emit refererToChangeWidget(View::None);
    return result;
}

void MainView::setupItem(DrillListItem *item, QString title, QString subtitle)
{
    item->setTitle(title);
    item->setSubtitle(subtitle);
}

void MainView::updateAutoUpdateSwitch()
{
    bool automatic = Settings::instance()->getAutoSync();
    timeButton->setDisabled(automatic);
    dateButton->setDisabled(automatic);
    timeZoneButton->setDisabled(automatic);
}

QString MainView::title() const
{
    return qtTrId(QtnDateTimeTitle);
}

void MainView::showDateView()
{
    if (!dateView) {
        dateView = new DateView;
    }
    dateView->appearSystemwide(MSceneWindow::KeepWhenDone);
}

void MainView::showTimeView()
{
    emit refererToChangeWidget(View::Main);
    changeWidget(View::Time);
}

void MainView::showTimeZoneView()
{
    emit refererToChangeWidget(View::Main);
    changeWidget(View::TimeZone);
}

void MainView::clockTypeCBoxActivatedSlot(int idx)
{
    Settings::instance()->setClockType(idx == 0 ? ClockTypeAnalog : ClockTypeDigital);
}

bool MainView::isViewCreated()
{
    return viewCreated;
}
