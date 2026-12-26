#include "timepickerview.h"
#include "timepickerview_p.h"

#include <MViewCreator>
#include <QDateTime>
#include <QFontMetrics>
#include <QGraphicsSceneMouseEvent>
#include <QPainter>
#include <QPen>
#include <QTimer>
#include <math.h>
#include "timepicker.h"

M_REGISTER_VIEW_NEW(TimePickerView, TimePicker)

qreal modulo(qreal value, int divisor)
{
    if (value > 0) {
        if (value > divisor)
            value -= divisor;
    } else {
        if (fabs(value) > divisor)
            value += divisor;
    }
    return value;
}

QString TimePickerViewPrivate::getFormatedNumberWithLeadingZero(int number) const
{
    QString text = locale.formatNumber(number);
    if (number < 10) {
        QString zero = locale.formatNumber(0);
        if (MLocale::directionForText(text) == Qt::RightToLeft)
            text.append(zero);
        else
            text.prepend(zero);
    }
    return text;
}

TimePickerViewPrivate::TimePickerViewPrivate() :
    controller(0),
    discMinutes(0),
    discHours(0),
    light(0),
    dialSize(0, 0),
    hourDialSize(0, 0),
    activeHand(None),
    hourAngle(0),
    minuteAngle(0),
    offset(0),
    timeFormat(MLocale::TwentyFourHourTimeFormat24h)
{
}

TimePickerViewPrivate::~TimePickerViewPrivate()
{
}

TimePickerView::TimePickerView(TimePicker *controller) :
    MWidgetView(controller),
    d_ptr(new TimePickerViewPrivate),
    m_angle(0),
    m_difference(0),
    m_radians(0),
    m_pressX(0),
    m_pressY(0),
    m_radius(0),
    m_hourSteps(0),
    m_minuteSteps(0),
    m_hoursPressed(false),
    m_minutesPressed(false),
    m_oldHour(0),
    m_hour(0),
    m_minute(0),
    m_feedbackTime(0)
{
    Q_D(TimePickerView);
    m_hourTimer = new QTimer(this);
    m_minuteTimer = new QTimer(this);
    connect(m_hourTimer, SIGNAL(timeout()), this, SLOT(animateHours()));
    connect(m_minuteTimer, SIGNAL(timeout()), this, SLOT(animateMinutes()));
    d->controller = controller;
    d->minuteAngle = d->controller->minutes() * 6;
    d->hourAngle = d->controller->hours() * 30;
    d->locale.connectSettings();
    connect(&d->locale, SIGNAL(settingsChanged()), this, SLOT(timeFormatChanged()));
    connect(this, SIGNAL(discReleased(void)), controller, SIGNAL(discReleased(void)));
    connect(this, SIGNAL(discPressed(const bool&,const bool&)), controller, SIGNAL(discPressed(const bool&,const bool&)));
    timeFormatChanged();
}

TimePickerView::~TimePickerView()
{
    delete d_ptr;
}

void TimePickerView::drawContents(QPainter *painter, const QStyleOptionGraphicsItem *option) const
{
    Q_D(const TimePickerView);
    Q_UNUSED(option);
    painter->setFont(style()->font());
    painter->setRenderHint(QPainter::SmoothPixmapTransform, true);
    painter->translate(size().width() / 2, size().height() / 2);
    QFontMetrics metrics = painter->fontMetrics();

    int width = d->dialSize.width();
    int height = d->dialSize.height();
    painter->save();
    painter->drawPixmap(-width / 2, -height / 2, width, height, *d->light);
    qreal rest = int(d->minuteAngle) % 6;
    painter->rotate(d->minuteAngle - rest);
    painter->drawPixmap(-width / 2, -height / 2, width, height, *d->discMinutes);
    painter->translate(0, -d->hourDialSize.width() / 2 - metrics.height() * 1.25);
    painter->rotate(rest - d->minuteAngle);
    QPen pen(painter->pen());
    pen.setColor(style()->minutesColor());
    painter->setPen(pen);
    QString minutes = d->getFormatedNumberWithLeadingZero(model()->minutes());
    painter->drawText(QRect(-metrics.width(minutes) / 2, -metrics.height() / 2, metrics.width(minutes), metrics.height()),
                      Qt::AlignCenter, minutes);
    painter->restore();

    painter->save();
    rest = int(d->hourAngle) % 30;
    painter->rotate(d->hourAngle - rest);
    painter->drawPixmap(-width / 2, -height / 2, width, height, *d->discHours);
    painter->translate(0, -d->hourDialSize.width() / 2 + metrics.height() * 0.8);
    painter->rotate(rest - d->hourAngle);
    qreal remainder = model()->hours() % 12;
    uchar hour;
    if (d->timeFormat == MLocale::TwelveHourTimeFormat24h)
        hour = remainder == 0 ? 12 : remainder;
    else
        hour = model()->hours();
    pen = painter->pen();
    pen.setColor(style()->hoursColor());
    painter->setPen(pen);
    QString hours = d->getFormatedNumberWithLeadingZero(hour);
    painter->drawText(QRect(-metrics.width(hours) / 2, -metrics.height() / 2, metrics.width(hours), metrics.height()),
                      Qt::AlignCenter, hours);
    painter->restore();
}

void TimePickerView::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    Q_D(TimePickerView);
    QPointF pos = event->pos();
    m_pressX = pos.x() - size().width() / 2;
    m_pressY = pos.y() - size().height() / 2;
    m_radius = sqrt(m_pressX * m_pressX + m_pressY * m_pressY);
    m_feedbackTime = QDateTime::currentMSecsSinceEpoch();
    style()->handsFeedback().play();
    m_angle = computeAngle(event->pos().x(), event->pos().y());
    if (m_radius < d->hourDialSize.width() / 2) {
        m_angle = qRound64(m_angle / 60) * 60;
        int hours = model()->hours();
        m_targetHour = m_angle / 30;
        m_hourSteps = m_targetHour - hours;
        if (m_hourSteps > 12)
            m_hourSteps -= 12;
        if (m_hourSteps < -12)
            m_hourSteps += 12;
        if (m_hourSteps > 6)
            m_hourSteps -= 12;
        if (m_hourSteps < -5)
            m_hourSteps += 12;
        m_targetHour = hours + m_hourSteps;
        if (m_targetHour < 0)
            m_targetHour += 24;
        else if (m_targetHour > 23)
            m_targetHour -= 24;
        m_hourTimer->start(10);
    } else if (m_radius < d->hourDialSize.width()) {
        m_angle = qRound64(m_angle / 30) * 30;
        m_targetMinutes = m_angle / 6;
        if (m_targetMinutes == 60)
            m_targetMinutes = 0;
        m_minuteSteps = m_targetMinutes - model()->minutes();
        if (m_minuteSteps > 30)
            m_minuteSteps -= 60;
        if (m_minuteSteps < -29)
            m_minuteSteps += 60;
        m_minuteTimer->start(10);
    }
}

void TimePickerView::animateHours()
{
    Q_D(TimePickerView);
    if (m_hourSteps != 0) {
        QPainter painter;
        if (m_hourSteps > 0) {
            d->hourAngle += 30;
            m_hourSteps--;
        } else {
            d->hourAngle -= 30;
            m_hourSteps++;
        }
        drawContents(&painter, 0);
        update();
    } else {
        m_hourTimer->stop();
        model()->setHours(m_targetHour);
        d->activeHand = TimePickerViewPrivate::Hours;
        emit discPressed(true, false);
        emit discReleased();
    }
}

void TimePickerView::animateMinutes()
{
    Q_D(TimePickerView);
    if (m_minuteSteps != 0) {
        QPainter painter;
        if (m_minuteSteps > 0) {
            d->minuteAngle += 6;
            m_minuteSteps--;
        } else {
            d->minuteAngle -= 6;
            m_minuteSteps++;
        }
        drawContents(&painter, 0);
        update();
    } else {
        m_minuteTimer->stop();
        model()->setMinutes(m_targetMinutes);
        d->activeHand = TimePickerViewPrivate::Minutes;
        emit discPressed(false, true);
        emit discReleased();
    }
}

void TimePickerView::mouseMoveEvent(QGraphicsSceneMouseEvent *event)
{
    if (m_hourSteps != 0 || m_minuteSteps != 0)
        return;
    Q_D(TimePickerView);
    QPointF pos = event->pos();
    m_moveX = pos.x() - size().width() / 2;
    m_moveY = pos.y() - size().height() / 2;
    m_angle = computeAngle(event->pos().x(), event->pos().y());
    m_angle -= d->offset;
    if (m_angle < 0)
        m_angle += 360;
    m_angle = modulo(m_angle, 360);
    m_hoursPressed = false;
    m_minutesPressed = false;
    switch (d->activeHand) {
    case TimePickerViewPrivate::Minutes:
        d->minuteAngle = m_angle;
        m_minutesPressed = true;
        m_minute = m_angle / 6;
        if (m_minute > 60)
            m_minute -= 0.5;
        if (m_minute != model()->minutes() && m_pressX != m_moveX) {
            if (m_pressY != m_moveY) {
                if (abs(QDateTime::currentMSecsSinceEpoch() - m_feedbackTime) >= style()->minFeedbackInterval()) {
                    m_feedbackTime = QDateTime::currentMSecsSinceEpoch();
                    style()->handsFeedback().play();
                }
                m_minutesChanged = true;
                model()->setMinutes(m_minute);
            }
        }
        break;
    case TimePickerViewPrivate::Hours:
        m_hoursPressed = true;
        m_oldHour = model()->hours();
        m_hour = 0;
        m_difference = m_angle - d->hourAngle;
        if (m_difference > 180) {
            d->hourAngle = m_angle;
            if (m_oldHour < 12)
                d->hourAngle += 360;
            d->hourAngle = modulo(d->hourAngle, 720);
            m_hour = d->hourAngle / 30;
        } else {
            if (m_oldHour > 12 || m_oldHour == 0)
                m_difference += 360;
            m_difference = modulo(m_difference, 360);
            if (m_difference <= -180)
                m_difference += 360;
            if (m_difference >= 180)
                m_difference -= 360;
            d->hourAngle += m_difference;
            d->hourAngle = modulo(d->hourAngle, 720);
            m_hour = d->hourAngle / 30;
        }
        if (m_hour != model()->hours()) {
            if (abs(QDateTime::currentMSecsSinceEpoch() - m_feedbackTime) >= style()->minFeedbackInterval()) {
                m_feedbackTime = QDateTime::currentMSecsSinceEpoch();
                style()->handsFeedback().play();
            }
            m_hoursChanged = true;
            model()->setHours(m_hour);
        }
        break;
    default:
        break;
    }
    emit discPressed(m_hoursPressed, m_minutesPressed);
}

void TimePickerView::mouseReleaseEvent(QGraphicsSceneMouseEvent *event)
{
    if (m_hourSteps != 0 || m_minuteSteps != 0)
        return;
    Q_D(TimePickerView);
    QPointF pos = event->pos();
    m_releaseX = pos.x() - size().width() / 2;
    m_releaseY = pos.y() - size().height() / 2;
    switch (d->activeHand) {
    case TimePickerViewPrivate::Hours:
        d->hourAngle = model()->hours() * 30;
        m_hoursChanged = false;
        break;
    case TimePickerViewPrivate::Minutes:
        d->minuteAngle = model()->minutes() * 6;
        m_minutesChanged = false;
        break;
    default:
        break;
    }
    d->activeHand = TimePickerViewPrivate::None;
    update();
    emit discReleased();
}

void TimePickerView::applyStyle()
{
    Q_D(TimePickerView);
    MWidgetView::applyStyle();
    d->discMinutes = style()->timepickerDiscMinutes();
    d->discHours = style()->timepickerDiscHours();
    d->light = style()->timepickerLightOne();
    d->dialSize = style()->dialSize();
    d->hourDialSize = style()->normalHourDialSize();
}

void TimePickerView::setupModel()
{
    MWidgetView::setupModel();
    update();
}

void TimePickerView::updateData(const QList<const char *> &modifications)
{
    Q_D(TimePickerView);
    MWidgetView::updateData(modifications);
    foreach (const char *member, modifications) {
        if (member == TimePickerModel::Minutes)
            d->minuteAngle = model()->minutes() * 6;
        else if (member == TimePickerModel::Hours)
            d->hourAngle = model()->hours() * 30;
    }
    update();
}

qreal TimePickerView::computeAngle(qreal x, qreal y)
{
    m_radians = 0;
    x -= size().width() / 2;
    y -= size().height() / 2;
    m_radius = sqrt(x * x + y * y);
    if (y >= 0)
        m_radians = 1.5708 + acos(x / m_radius);
    else if (x < 0)
        m_radians = 4.7124 - asin(y / m_radius);
    else
        m_radians = 1.5708 + asin(y / m_radius);
    return m_radians * 180 / 3.1416;
}

void TimePickerView::timeFormatChanged()
{
    Q_D(TimePickerView);
    d->timeFormat = d->locale.timeFormat24h();
    if (d->timeFormat == MLocale::LocaleDefaultTimeFormat24h) {
        if (d->locale.defaultTimeFormat24h() == MLocale::TwelveHourTimeFormat24h)
            d->timeFormat = MLocale::TwelveHourTimeFormat24h;
        else
            d->timeFormat = MLocale::TwentyFourHourTimeFormat24h;
    }
}
