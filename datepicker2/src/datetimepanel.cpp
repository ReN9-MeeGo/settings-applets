#include "datetimepanel.h"

#include <MWidgetCreator>
#include <QTime>

M_REGISTER_WIDGET(DateTimePanel)

class DateTimePanelPrivate
{
public:
    DateTimePanelPrivate(DateTimePanel *q);
    ~DateTimePanelPrivate();

    MLocale *locale;         // 0x0

private:
    Q_DECLARE_PUBLIC(DateTimePanel)

    DateTimePanel *q_ptr;    // 0x4
};

DateTimePanelPrivate::DateTimePanelPrivate(DateTimePanel *q) :
    locale(MLocale::createSystemMLocale()),
    q_ptr(q)
{
    locale->connectSettings();
}

DateTimePanel::DateTimePanel(const QDateTime &dateTime, MLocale::DateType dateType,
                             MLocale::TimeType timeType) :
    MWidgetController(new DateTimePanelModel, 0),
    d_ptr(new DateTimePanelPrivate(this))
{
    Q_D(DateTimePanel);
    model()->beginTransaction();
    model()->setLocale(d->locale);
    model()->setDateTime(dateTime);
    model()->setDateFormat(dateType);
    model()->setTimeFormat(timeType);
    model()->commitTransaction();
    connect(d->locale, SIGNAL(settingsChanged()), this, SLOT(qmTimeOrSettingsChanged()));
    qmTimeOrSettingsChanged();
}

DateTimePanel::DateTimePanel(const QDateTime &dateTime, MLocale::DateType dateType,
                             MLocale::TimeType timeType, QGraphicsItem *parent) :
    MWidgetController(new DateTimePanelModel, parent),
    d_ptr(new DateTimePanelPrivate(this))
{
    Q_D(DateTimePanel);
    model()->beginTransaction();
    model()->setLocale(d->locale);
    model()->setDateTime(dateTime);
    model()->setDateFormat(dateType);
    model()->setTimeFormat(timeType);
    model()->commitTransaction();
    connect(d->locale, SIGNAL(settingsChanged()), this, SLOT(qmTimeOrSettingsChanged()));
    qmTimeOrSettingsChanged();
}

DateTimePanel::DateTimePanel() :
#ifndef NON_MATCHING
    MWidgetController(new DateTimePanelModel, 0)
#else
    MWidgetController(new DateTimePanelModel, 0),
    d_ptr(new DateTimePanelPrivate(this))
#endif
{
}

DateTimePanel::DateTimePanel(QGraphicsItem *parent) :
#ifndef NON_MATCHING
    MWidgetController(new DateTimePanelModel, parent)
#else
    MWidgetController(new DateTimePanelModel, parent),
    d_ptr(new DateTimePanelPrivate(this))
#endif
{
}

DateTimePanel::~DateTimePanel()
{
    delete d_ptr;
    d_ptr = 0;
}

void DateTimePanel::setTime(const QDateTime &dateTime)
{
    model()->beginTransaction();
    model()->setDateTime(dateTime);
    model()->setAm(dateTime.time().hour() < 12);
    model()->commitTransaction();
}

void DateTimePanel::setAm(bool am)
{
    if (model()->am() != am) {
        model()->setAm(am);
        model()->setDateTime(model()->dateTime().addSecs(model()->am() ? -43200 : 43200));
    }
}

const QDateTime &DateTimePanel::time()
{
    return model()->dateTime();
}

bool DateTimePanel::isAm()
{
    return model()->am();
}

void DateTimePanel::setAmStyle(QString style)
{
    model()->setAmStyle(style);
}

void DateTimePanel::setPmStyle(QString style)
{
    model()->setPmStyle(style);
}

void DateTimePanel::setTimeStyle(QString style)
{
    model()->setTimeStyle(style);
}

void DateTimePanel::setAmAlignment(Qt::Alignment alignment)
{
    model()->setAmAlignment(alignment);
}

void DateTimePanel::setCustomDateFormat(const QString &format)
{
    model()->setCustomDateFormat(format);
}

void DateTimePanel::setIcuCustomDateFormat(bool icu)
{
    model()->setIcuCustomDateFormat(icu);
}

bool DateTimePanel::isClock12h()
{
    return model()->clock12h();
}

void DateTimePanel::qmTimeOrSettingsChanged()
{
    Q_D(DateTimePanel);
    MLocale::TimeFormat24h format = d->locale->timeFormat24h();
    if (format == MLocale::LocaleDefaultTimeFormat24h)
        format = d->locale->defaultTimeFormat24h();
    bool clock12h = format == MLocale::TwelveHourTimeFormat24h;
    if (model()->clock12h() != clock12h)
        model()->setClock12h(clock12h);
    else
        emit localeUpdated();
}

void DateTimePanel::updateData(const QList<const char*> &modifications)
{
    MWidgetController::updateData(modifications);
    foreach (const char *member, modifications) {
        if (member == DateTimePanelModel::DateTime)
            emit timeChanged();
    }
}

DateTimePanelPrivate::~DateTimePanelPrivate()
{
    delete locale;
    locale = 0;
}
