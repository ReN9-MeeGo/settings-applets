#include "dateview.h"
#include "datepicker.h"
#include "settings.h"
#include "textid.h"
#include "titlewidget.h"
#include <MBasicSheetHeader>
#include <MGridLayoutPolicy>
#include <MLabel>
#include <MLayout>
#include <MLinearLayoutPolicy>
#include <MLocale>
#include <MStylableWidget>
#include <MWidgetCreator>
#include <QAction>
#include <QTimer>

M_REGISTER_WIDGET_NO_CREATE(DateView)

DateView::DateView()
{
    setSystemwideModeOrientation(FollowsCurrentAppWindowOrientation);
    viewCreated = false;
    initWidget();
    QTimer::singleShot(0, this, SLOT(finishView()));
}

DateView::~DateView()
{
    delete locale;
}

void DateView::initWidget()
{
    MStylableWidget *container = new MStylableWidget;
    setObjectName("dateView");
    setStyleName("Inverted");

    MLayout *layout = new MLayout;
    layout->setContentsMargins(0, 0, 0, 0);
    MGridLayoutPolicy *landscape = new MGridLayoutPolicy(layout);
    MLinearLayoutPolicy *portrait = new MLinearLayoutPolicy(layout, Qt::Vertical);
    portrait->setContentsMargins(0, 0, 0, 5);
    landscape->setContentsMargins(0, 0, 0, 0);
    landscape->setSpacing(0);
    portrait->setSpacing(0);
    layout->setLandscapePolicy(landscape);
    layout->setPortraitPolicy(portrait);
    container->setLayout(layout);

    TitleWidget *title = new TitleWidget(qtTrId(QtnCommTimeDatepickerTitle));
    portrait->addItem(title);
    landscape->addItem(title, 0, 0, 1, 1);

    MStylableWidget *spacer = new MStylableWidget;
    spacer->setContentsMargins(0, 0, 0, 0);
    spacer->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    spacer->setStyleName("BigSpacer");
    portrait->addItem(spacer);
    landscape->addItem(spacer, 1, 0, 1, 1);

    dateLabel = new MLabel;
    dateLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    dateLabel->setAlignment(Qt::AlignCenter);
    dateLabel->setObjectName("DateLabel");
    landscape->addItem(dateLabel, 2, 0, 1, 1, Qt::AlignCenter);
    portrait->addItem(dateLabel, Qt::AlignCenter);

    QGraphicsWidget *filler = new QGraphicsWidget;
    filler->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    landscape->addItem(filler, 3, 0, 1, 1);
    portrait->addStretch();

    picker = new DatePicker(0, true);
    picker->setObjectName("m_MonthWidget");
    picker->setContentsMargins(0, 0, 0, 0);
    landscape->addItem(picker, 0, 1, 4, 1);
    portrait->addItem(picker, Qt::AlignCenter);

    locale = MLocale::createSystemMLocale();
    displayDate();
    setCentralWidget(container);
    addHeader();
}

void DateView::addHeader()
{
    MBasicSheetHeader *header = new MBasicSheetHeader;
    header->setStyleName("Inverted");
    header->setNegativeAction(new QAction(qtTrId("qtn_comm_cancel"), header));
    QAction *done = new QAction(qtTrId("qtn_comm_command_done"), header);
    done->setEnabled(false);
    header->setPositiveAction(done);
    connect(header->negativeAction(), SIGNAL(triggered()), this, SLOT(cancelSlot()));
    connect(header->positiveAction(), SIGNAL(triggered()), this, SLOT(acceptDate()));
    setHeaderWidget(header);
}

void DateView::daySelected(int year, int month, int day)
{
    this->year = year;
    this->month = month;
    this->day = day;
    QDateTime dateTime = QDateTime::currentDateTime();
    dateTime.setDate(QDate(year, month, day));
    displayDate();
    disconnect(Settings::instance(), SIGNAL(datetimeChanged()), this, SLOT(timeOrDateChangedSlot()));
    disconnect(Settings::instance(), SIGNAL(dateChanged()), this, SLOT(timeOrDateChangedSlot()));
}

void DateView::finishView()
{
    if (isViewCreated()) {
        return;
    }
    connect(picker, SIGNAL(daySelected(int,int,int)), this, SLOT(daySelected(int,int,int)));
    picker->updateContent();
    picker->setEarliestAllowedDay(2011, 1, 1);
    picker->setLatestAllowedDay(2037, 12, 31);
    Settings::instance()->getDate(year, month, day);
    timeOrDateChangedSlot();
    connect(Settings::instance(), SIGNAL(datetimeChanged()), this, SLOT(timeOrDateChangedSlot()));
    connect(Settings::instance(), SIGNAL(dateChanged()), this, SLOT(timeOrDateChangedSlot()));
    retranslateUi();
    viewCreated = true;
    setDoneButtonEnabled(false);
}

void DateView::cancelSlot()
{
    dismiss();
    timeOrDateChangedSlot();
    QDate date = QDate::currentDate();
    picker->scrollToDate(date.year(), date.month(), date.day());
}

void DateView::timeOrDateChangedSlot()
{
    bool blocked = picker->blockSignals(true);
    int year, month, day;
    Settings::instance()->getDate(year, month, day);
    this->year = year;
    this->month = month;
    this->day = day;
    picker->setSelectedDay(year, month, day);
    picker->updateContent();
    QDateTime dateTime = QDateTime::currentDateTime();
    dateTime.setDate(QDate(year, month, day));
    displayDate();
    picker->blockSignals(blocked);
    setDoneButtonEnabled(true);
}

void DateView::displayDate()
{
    QDate date = picker->selectedDay();
    QDateTime dateTime = QDateTime::currentDateTime();
    dateTime.setDate(date);
    QString text = locale->formatDateTime(dateTime, MLocale::DateShort, MLocale::TimeNone);
    if (!(dateLabel->text() == text)) {
        dateLabel->setText(text);
        setDoneButtonEnabled(true);
    }
}

void DateView::acceptDate()
{
    if (!Settings::instance()->setDate(year, month, day)) {
        qDebug("Could not set date.");
    }
    dismiss();
}

void DateView::enterDisplayEvent()
{
    setDoneButtonEnabled(false);
}

void DateView::setDoneButtonEnabled(bool enabled)
{
    MBasicSheetHeader *header = qobject_cast<MBasicSheetHeader *>(headerWidget());
    if (header) {
        QAction *done = header->positiveAction();
        if (done) {
            done->setEnabled(enabled);
        }
    }
}

QString DateView::title() const
{
    return qtTrId(QtnCommTimeDatepickerTitle);
}

bool DateView::isViewCreated()
{
    return viewCreated;
}

void DateView::retranslateUi()
{
}
