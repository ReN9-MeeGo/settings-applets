#include "timeview.h"
#include "settings.h"
#include "textid.h"
#include "timepicker.h"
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
#include <QDebug>
#include <QTimer>

M_REGISTER_WIDGET_NO_CREATE(TimeView)

void TimeView::acceptTime()
{
    qDebug() << "Time from timepicker is" << picker->hours() << picker->minutes();
    if (timeChanged) {
        if (!Settings::instance()->setTime(picker->hours(), picker->minutes())) {
            qWarning("Could not set time.");
        }
    }
    dismiss();
}

TimeView::TimeView() :
    updating(false),
    timeChanged(false)
{
    viewCreated = false;
    initWidget();
    QTimer::singleShot(0, this, SLOT(finishView()));
}

TimeView::~TimeView()
{
    delete locale;
}

void TimeView::initWidget()
{
    MStylableWidget *container = new MStylableWidget;
    setObjectName("timeView");
    setStyleName("Inverted");

    MLayout *layout = new MLayout;
    MGridLayoutPolicy *landscape = new MGridLayoutPolicy(layout);
    MLinearLayoutPolicy *portrait = new MLinearLayoutPolicy(layout, Qt::Vertical);
    portrait->setContentsMargins(0, 0, 0, 0);
    landscape->setContentsMargins(0, 0, 0, 0);
    layout->setLandscapePolicy(landscape);
    layout->setPortraitPolicy(portrait);
    container->setLayout(layout);

    TitleWidget *title = new TitleWidget(qtTrId(QtnCommTimeTimepickerTitle));
    portrait->addItem(title);
    landscape->addItem(title, 0, 0, 1, 1);

    MStylableWidget *spacer = new MStylableWidget;
    spacer->setContentsMargins(0, 0, 0, 0);
    spacer->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    spacer->setStyleName("BigSpacer");
    portrait->addItem(spacer);
    landscape->addItem(spacer, 1, 0, 1, 1);

    locale = MLocale::createSystemMLocale();
    createTimeLabelsLayout();
    portrait->addItem(labelsLayout, Qt::AlignCenter);
    landscape->addItem(labelsLayout, 3, 0, 1, 1, Qt::AlignHCenter);
    pickerReleasedSlot();

    picker = new TimePicker;
    picker->setObjectName("TimePicker");
    picker->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    QGraphicsWidget *filler = new QGraphicsWidget;
    filler->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    portrait->addStretch();
    portrait->addItem(picker, Qt::AlignHCenter | Qt::AlignBottom);
    landscape->addItem(filler, 4, 0, 1, 1);
    landscape->addItem(picker, 0, 1, 4, 1, Qt::AlignCenter);

    displayTime();
    setCentralWidget(container);
    addHeader();
}

void TimeView::pickerTimeChangedSlot(int hour, int min)
{
    if (updating) {
        return;
    }
    updating = true;
    timeChanged = true;
    QDateTime dateTime = QDateTime::currentDateTime();
    dateTime.setTime(QTime(hour, min));
    displayTime();
    disconnect(Settings::instance(), SIGNAL(datetimeChanged()), this, SLOT(timeOrDateChangedSlot()));
    disconnect(Settings::instance(), SIGNAL(timeChanged()), this, SLOT(timeOrDateChangedSlot()));
    updating = false;
}

void TimeView::finishView()
{
    if (isViewCreated()) {
        return;
    }
    connect(picker, SIGNAL(timeChanged(int, int)), this, SLOT(pickerTimeChangedSlot(int, int)));
    connect(picker, SIGNAL(discPressed(const bool, const bool)), this, SLOT(pickerPressedSlot(const bool, const bool)));
    connect(picker, SIGNAL(discReleased()), this, SLOT(pickerReleasedSlot()));
    timeOrDateChangedSlot();
    connect(Settings::instance(), SIGNAL(datetimeChanged()), this, SLOT(timeOrDateChangedSlot()));
    connect(Settings::instance(), SIGNAL(timeChanged()), this, SLOT(timeOrDateChangedSlot()));
    retranslateUi();
    viewCreated = true;
    setDoneButtonEnabled(false);
}

void TimeView::timeOrDateChangedSlot()
{
    updating = true;
    int hour, minute;
    Settings::instance()->getTime(hour, minute);
    picker->setHours(hour);
    picker->setMinutes(minute);
    QDateTime dateTime = QDateTime::currentDateTime();
    dateTime.setTime(QTime(hour, minute));
    displayTime();
    updating = false;
}

void TimeView::pickerPressedSlot(bool hour, bool minute)
{
    if (hour) {
        hourLabel->setStyleName("TimeLabelChanged");
    }
    if (minute) {
        minuteLabel->setStyleName("TimeLabelChanged");
    }
}

void TimeView::createTimeLabelsLayout()
{
    hourLabel = new MLabel;
    separatorLabel = new MLabel(":");
    separatorLabel->setStyleName("TimeLabel");
    minuteLabel = new MLabel;
    ampmLabel = new MLabel;
    ampmLabel->setStyleName("AmPmLabel");

    hourLabel->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    separatorLabel->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    minuteLabel->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    ampmLabel->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    hourLabel->setContentsMargins(0, 0, 0, 0);
    separatorLabel->setContentsMargins(0, 0, 0, 0);
    minuteLabel->setContentsMargins(0, 0, 0, 0);
    ampmLabel->setContentsMargins(0, 0, 0, 0);

    labelsLayout = new MLayout;
    labelsLayout->setContentsMargins(0, 0, 0, 0);
    ampmFirstPolicy = new MLinearLayoutPolicy(labelsLayout, Qt::Horizontal);
    ampmFirstPolicy->setSpacing(0);
    ampmFirstPolicy->setContentsMargins(0, 0, 0, 0);
    ampmLastPolicy = new MLinearLayoutPolicy(labelsLayout, Qt::Horizontal);
    ampmLastPolicy->setSpacing(0);
    ampmLastPolicy->setContentsMargins(0, 0, 0, 0);
    noAmpmPolicy = new MLinearLayoutPolicy(labelsLayout, Qt::Horizontal);
    noAmpmPolicy->setSpacing(0);
    noAmpmPolicy->setContentsMargins(0, 0, 0, 0);

    ampmFirstPolicy->addItem(ampmLabel, Qt::AlignCenter);
    ampmFirstPolicy->addItem(hourLabel, Qt::AlignVCenter);
    ampmFirstPolicy->addItem(separatorLabel, Qt::AlignVCenter);
    ampmFirstPolicy->addItem(minuteLabel, Qt::AlignVCenter);

    ampmLastPolicy->addItem(hourLabel, Qt::AlignVCenter);
    ampmLastPolicy->addItem(separatorLabel, Qt::AlignVCenter);
    ampmLastPolicy->addItem(minuteLabel, Qt::AlignVCenter);
    ampmLastPolicy->addItem(ampmLabel, Qt::AlignCenter);

    noAmpmPolicy->addItem(hourLabel, Qt::AlignVCenter);
    noAmpmPolicy->addItem(separatorLabel, Qt::AlignVCenter);
    noAmpmPolicy->addItem(minuteLabel, Qt::AlignVCenter);
}

void TimeView::displayTime()
{
    int hours = picker->hours();
    int minutes = picker->minutes();
    QDateTime dateTime(QDate(1970, 1, 3), QTime(hours, minutes));
    QString time = locale->formatDateTime(dateTime, MLocale::DateNone, MLocale::TimeShort);
    QString hour;
    QString separator;
    QString minute;
    QString ampm;
    bool ampmFirst = false;

    int start = time.indexOf(QRegExp("\\d"));
    int end = time.indexOf(QRegExp("\\D"), start);
    if (start != 0) {
        ampm = time.left(start);
        ampmFirst = true;
    }
    separator = time.at(end);
    end++;
    if (time.at(end + 1).isDigit()) {
        end += 2;
    } else {
        end++;
    }
    if (!ampmFirst) {
        ampm = time.right(time.length() - end);
    }

    if (ampm.isEmpty()) {
        hour = locale->formatDateTimeICU(dateTime, "HH");
    } else {
        hour = locale->formatDateTimeICU(dateTime, "hh");
    }
    minute = locale->formatDateTimeICU(dateTime, "mm");

    ampmLabel->setText(ampm);
    hourLabel->setText(hour);
    separatorLabel->setText(separator);
    minuteLabel->setText(minute);

    if (ampm.isEmpty()) {
        labelsLayout->setPolicy(noAmpmPolicy);
    } else {
        if (time.isRightToLeft()) {
            ampmFirst = !ampmFirst;
        }
        if (ampmFirst) {
            labelsLayout->setPolicy(ampmFirstPolicy);
        } else {
            labelsLayout->setPolicy(ampmLastPolicy);
        }
    }
    setDoneButtonEnabled(true);
}

void TimeView::addHeader()
{
    MBasicSheetHeader *header = new MBasicSheetHeader;
    header->setStyleName("Inverted");
    header->setNegativeAction(new QAction(qtTrId("qtn_comm_cancel"), header));
    QAction *done = new QAction(qtTrId("qtn_comm_command_done"), header);
    done->setEnabled(false);
    header->setPositiveAction(done);
    connect(header->negativeAction(), SIGNAL(triggered()), this, SLOT(dismiss()));
    connect(header->positiveAction(), SIGNAL(triggered()), this, SLOT(acceptTime()));
    setHeaderWidget(header);
}

void TimeView::pickerReleasedSlot()
{
    hourLabel->setStyleName("TimeLabel");
    minuteLabel->setStyleName("TimeLabel");
}

void TimeView::enterDisplayEvent()
{
    setDoneButtonEnabled(false);
}

void TimeView::setDoneButtonEnabled(bool enabled)
{
    MBasicSheetHeader *header = qobject_cast<MBasicSheetHeader *>(headerWidget());
    if (header) {
        QAction *done = header->positiveAction();
        if (done) {
            done->setEnabled(enabled);
        }
    }
}

QString TimeView::title() const
{
    return qtTrId(QtnCommTimeTimepickerTitle);
}

bool TimeView::isViewCreated()
{
    return viewCreated;
}

void TimeView::retranslateUi()
{
}
