#include "datepicker.h"
#include "scrollcanvas.h"
#include <MAbstractCellCreator>
#include <MApplication>
#include <MApplicationWindow>
#include <MBasicListItem>
#include <MBasicSheetHeader>
#include <MButton>
#ifdef NON_MATCHING
#include <MDeviceProfile>
#endif
#include <MGridLayoutPolicy>
#include <MLabel>
#include <MLayout>
#include <MLibrary>
#include <MList>
#include <MLocale>
#include <MPannableViewport>
#include <MSceneManager>
#include <MSheet>
#include <QAbstractListModel>
#include <QAction>
#include <QBitArray>
#include <QCache>
#include <QDebug>
#include <QGraphicsGridLayout>
#include <QGraphicsSceneMouseEvent>
#include <QItemSelectionModel>
#include <QPainter>
#include <QPixmap>
#include <QPointer>
#include <QTimer>

M_LIBRARY

uint qHash(const QDate &date);

class MonthGridWidget;

#ifdef NON_MATCHING
// The day images are made for the 254 ppi of the N9.
static QSize imageSize(const MScalableImage *image)
{
    return image->pixmap()->size() * (MDeviceProfile::instance()->pixelsPerInch().width() / 254.0);
}
#endif

class DatePickerPrivate    // sizeof 0xd0
{
    Q_DECLARE_PUBLIC(DatePicker)

public:
    DatePickerPrivate(DatePicker *q, const QDate &date, const MCalendar &calendar, bool markToday);
    virtual ~DatePickerPrivate();

    void init();
    void deleteMonthSheet();
    bool magnifierVisible() const;
    void clearCenterWidget();
    static int monthsBetween(const QDate &first, const QDate &last);
    M::Orientation orientation() const;
    int dayNameCellHeight() const;
    int leftOffset() const;
    int cellHeight() const;
    int cellWidth() const;
    bool isInsideGrid(const QPoint &point) const;
    void hideMagnifier();
    void showMagnifier(const QPoint &point, const QString &text);
    QDate firstVisibleDate(const QDate &date) const;
    void notifyHighlighter();
    void setCurrentMonth(const QDate &date);
    void setWorkingDays(int days);
    void setWorkingDay(int day, bool working);
    void updateGridSize(const M::Orientation &orientation);
    void readCalendarDefaults();
    QPoint pointToCell(const QPoint &point) const;
    QPoint centerPointForCell(const QPoint &cell) const;
    QDate dateAtPoint(const QPoint &point) const;
    QString weekDayName(int day);
    QString weekNumber(const QDate &date);
    QString dayText(const QDate &date);
    void updateMonthButtons();

    QDate currentMonth;                       // 0x04
    QDate selectedDay;                        // 0x08
    QDate earliestDay;                        // 0x0c
    QDate latestDay;                          // 0x10
    MCalendar calendar;                       // 0x14
    MCalendar formatCalendar;                 // 0x1c
    int firstDayOfWeek;                       // 0x24
    bool weekDayNamesVisible;                 // 0x28
    bool weekNumbersVisible;                  // 0x29
    MLocale locale;                           // 0x2c
    ScrollCanvas *canvas;                     // 0x38
    QVector<QGraphicsWidget*> monthWidgets;   // 0x3c
    QPointer<MLabel> magnifier;               // 0x40
    QPointer<MSheet> monthSheet;              // 0x44
    bool scrolling;                           // 0x48
    bool contentChanged;                      // 0x49
    QBitArray workingDays;                    // 0x4c
    DatePickerHighlighter *highlighter;       // 0x50
    QCache<QDate, QString> dayTexts;          // 0x54
    QCache<QDate, QString> weekNumbers;       // 0x6c
    QCache<int, QString> weekDayNames;        // 0x84
    bool markToday;                           // 0x9c
    QTimer magnifierTimer;                    // 0xa0
    QPoint pressedPoint;                      // 0xb8
    QString pressedText;                      // 0xc0
    Qt::LayoutDirection textDirection;        // 0xc4
    bool workingDaysSet;                      // 0xc8
    DatePicker *q_ptr;                        // 0xcc
};

// Draws the days of one month through a cached pixmap.
class MonthGridDelegate : public QGraphicsWidget    // sizeof 0x30
{
public:
    MonthGridDelegate(DatePicker *picker, DatePickerPrivate *dd)
        : m_picker(picker), d(dd), m_date(QDate::currentDate())
    {
    }
    virtual ~MonthGridDelegate() {}

    virtual void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
    {
        Q_UNUSED(option);
        Q_UNUSED(widget);

        if (!parentItem())
            return;

        QRectF parentRect = parentItem()->boundingRect();
        if (pos().x() >= parentRect.width() || pos().y() >= parentRect.height())
            return;

        if (m_pixmap.isNull()) {
            m_pixmap = QPixmap(boundingRect().size().toSize());
            m_pixmap.fill(Qt::transparent);
            QPainter pixmapPainter(&m_pixmap);
            pixmapPainter.setRenderHints(QPainter::TextAntialiasing | QPainter::HighQualityAntialiasing);
            drawMonth(&pixmapPainter);
        }
        painter->setRenderHints(QPainter::SmoothPixmapTransform | QPainter::HighQualityAntialiasing);
        painter->drawPixmap(QPointF(0, 0), m_pixmap);
    }

    void setDate(const QDate &date)
    {
        m_date = date;
        update();
    }

    void clearPixmap()
    {
        m_pixmap = QPixmap();
        d->contentChanged = false;
    }

    QDate date() const { return m_date; }

private:
    void drawMonth(QPainter *painter)
    {
        int daysInWeek = d->calendar.daysInWeek();
        int cellWidth = d->cellWidth();
        int cellHeight = d->cellHeight();

        const DatePickerStyleContainer &style = m_picker->style();
        const MScalableImage *currentDayImage = style->currentDayImage();
        const MScalableImage *selectedCurrentDayImage = style->selectedCurrentDayImage();
        const MScalableImage *selectedDayImage = style->selectedDayImage();
        const MScalableImage *currentMonthImage = style->currentMonthImage();
        const MScalableImage *otherMonthImage = style->otherMonthImage();
        const MScalableImage *currentDayHighlightImage = style->currentDayHighlightImage();
        const MScalableImage *weekendDayHighlightImage = style->weekendDayHighlightImage();
        const MScalableImage *selectedDayHighlightImage = style->selectedDayHighlightImage();
        const MScalableImage *currentMonthHighlightImage = style->currentMonthHighlightImage();
        const MScalableImage *otherMonthHighlightImage = style->otherMonthHighlightImage();

        QTextOption textOption(Qt::AlignCenter);

        if (d->weekDayNamesVisible) {
            QFont font(style->weekDayNameFont());
            painter->setFont(font);
            QRect rect(d->leftOffset(), 0, cellWidth, style->dayNameCellHeight());
            for (int i = 0; i < daysInWeek; ++i) {
                int day = d->textDirection == Qt::RightToLeft ? d->firstDayOfWeek + daysInWeek - (i + 1)
                                                             : d->firstDayOfWeek + i;
                QString name = d->weekDayName(day % daysInWeek);
                if (!d->workingDays.testBit((day - 1) % daysInWeek))
                    painter->setPen(style->weekDayNameWeekendColor());
                else
                    painter->setPen(style->weekDayNameColor());
                painter->drawText(rect, name, textOption);
                rect.translate(cellWidth, 0);
            }
        }

        QDate firstDate = d->firstVisibleDate(m_date);
        QDate date = firstDate;

        if (d->weekNumbersVisible && d->orientation() == M::Landscape) {
            painter->setFont(style->weekNumberFont());
            painter->setPen(style->weekNumberColor());
            QRect rect(0, d->dayNameCellHeight(), style->weekNumberCellWidth(), cellHeight);
            for (int i = 0; i < 6; ++i) {
                QString number = d->weekNumber(date);
                date = date.addDays(daysInWeek);
                painter->drawText(rect, number, textOption);
                rect.translate(0, cellHeight);
            }
        }

        QDate today = QDate::currentDate();
        date = firstDate;
        for (int row = 0; row < 6; ++row) {
            for (int i = 0; i < daysInWeek; ++i) {
                const MScalableImage *background = otherMonthImage;
                if (date.month() == m_date.month() && date.year() == m_date.year())
                    background = currentMonthImage;

                const MScalableImage *highlightImage = NULL;
                bool specialDay = false;
                const MScalableImage *dayImage = NULL;
                if (d->markToday && date == today) {
                    if (d->selectedDay == today) {
                        painter->setFont(style->selectedCurrentDayFont());
                        painter->setPen(style->selectedCurrentDayColor());
                        highlightImage = selectedDayHighlightImage;
                        dayImage = selectedCurrentDayImage;
                    } else {
                        painter->setFont(style->currentDayFont());
                        painter->setPen(style->currentDayColor());
                        highlightImage = currentDayHighlightImage;
                        dayImage = currentDayImage;
                    }
                    specialDay = true;
                } else if (d->selectedDay == date) {
                    painter->setFont(style->selectedDayFont());
                    painter->setPen(style->selectedDayColor());
                    highlightImage = selectedDayHighlightImage;
                    dayImage = selectedDayImage;
                    specialDay = true;
                } else {
                    bool weekend = !d->workingDays.testBit(date.dayOfWeek() - 1);
                    if (date.month() == m_date.month() && date.year() == m_date.year()) {
                        if (weekend) {
                            painter->setFont(style->currentMonthSundayFont());
                            painter->setPen(style->currentMonthSundayColor());
                            highlightImage = weekendDayHighlightImage;
                        } else {
                            painter->setFont(style->currentMonthFont());
                            painter->setPen(style->currentMonthColor());
                            highlightImage = currentMonthHighlightImage;
                        }
                    } else {
                        if (weekend) {
                            painter->setFont(style->otherMonthSundayFont());
                            painter->setPen(style->otherMonthSundayColor());
                            highlightImage = otherMonthHighlightImage;
                        } else {
                            painter->setFont(style->otherMonthFont());
                            painter->setPen(style->otherMonthColor());
                            highlightImage = otherMonthHighlightImage;
                        }
                    }
                }

                QString text = d->dayText(date);
                int column = d->textDirection == Qt::RightToLeft ? daysInWeek - 1 - i : i;
                int x = d->leftOffset() + column * d->cellWidth();
                int y = d->dayNameCellHeight() + row * d->cellHeight();
                QRect rect(x, y, cellWidth, cellHeight);

                if (background)
                    background->draw(rect, painter);
                if (specialDay) {
#ifdef NON_MATCHING
                    QRect imageRect(QPoint(0, 0), imageSize(dayImage));
                    imageRect.moveCenter(rect.center());
                    dayImage->draw(imageRect, painter);
#else
                    int imageX = rect.center().x() - dayImage->pixmap()->size().width() / 2;
                    int imageY = rect.center().y() - dayImage->pixmap()->size().height() / 2;
                    dayImage->draw(imageX, imageY, dayImage->pixmap()->size().width(),
                                   dayImage->pixmap()->size().height(), painter);
#endif
                }
                if (d->highlighter && d->highlighter->isHighlighted(date)) {
#ifdef NON_MATCHING
                    const QSize size = imageSize(highlightImage);
                    highlightImage->draw(rect.center().x() - size.width() / 2,
                                         rect.bottom() + 1 - size.height() + style->highlightImageYOffset(),
                                         size.width(), size.height(), painter);
#else
                    int imageX = rect.center().x() - highlightImage->pixmap()->size().width() / 2;
                    int imageY = rect.bottom() + 1 - highlightImage->pixmap()->size().height()
                                 + style->highlightImageYOffset();
                    highlightImage->draw(imageX, imageY, highlightImage->pixmap()->size().width(),
                                         highlightImage->pixmap()->size().height(), painter);
#endif
                }
                painter->drawText(rect, text, textOption);
                date = date.addDays(1);
            }
        }
    }

    DatePicker *m_picker;    // 0x18
    DatePickerPrivate *d;    // 0x1c
    QDate m_date;            // 0x20
    QPixmap m_pixmap;        // 0x24
};

class MonthGridWidget : public MStylableWidget    // sizeof 0x38
{
public:
    MonthGridWidget(DatePicker *picker, DatePickerPrivate *dd)
        : MStylableWidget(NULL), m_picker(picker), d(dd)
    {
        m_spacer = new MStylableWidget(this);
        m_prevButton = new MButton(this);
        m_nextButton = new MButton(this);
        m_monthButton = new MButton(this);
        m_delegate = new MonthGridDelegate(picker, dd);

        QObject::connect(m_prevButton, SIGNAL(clicked()), m_picker, SLOT(prevMonth()));
        QObject::connect(m_nextButton, SIGNAL(clicked()), m_picker, SLOT(nextMonth()));
        QObject::connect(m_monthButton, SIGNAL(clicked()), m_picker, SLOT(monthButtonClicked()));

        MLayout *layout = new MLayout(this);
        setLayout(layout);
        MGridLayoutPolicy *landscapePolicy = new MGridLayoutPolicy(layout);
        MGridLayoutPolicy *portraitPolicy = new MGridLayoutPolicy(layout);
        landscapePolicy->setContentsMargins(0, 0, 0, 0);
        landscapePolicy->setSpacing(0);
        portraitPolicy->setContentsMargins(0, 0, 0, 0);
        portraitPolicy->setSpacing(0);
        layout->setLandscapePolicy(landscapePolicy);
        layout->setPortraitPolicy(portraitPolicy);

        m_spacer->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);

        landscapePolicy->addItem(m_spacer, 0, 0);
        landscapePolicy->addItem(m_prevButton, 0, 1);
        landscapePolicy->addItem(m_monthButton, 0, 2);
        landscapePolicy->addItem(m_nextButton, 0, 3);
        landscapePolicy->addItem(m_delegate, 2, 0, 1, 4, Qt::AlignCenter);

        portraitPolicy->addItem(m_prevButton, 0, 0);
        portraitPolicy->addItem(m_monthButton, 0, 1);
        portraitPolicy->addItem(m_nextButton, 0, 2);
        portraitPolicy->addItem(m_delegate, 2, 0, 1, 3, Qt::AlignCenter);
    }
    virtual ~MonthGridWidget() {}
    virtual const char *styleType() const { return "MWidgetStyle"; }

    virtual void applyStyle()
    {
        m_prevButton->setStyleName(m_picker->style()->prevButtonStyle());
        m_nextButton->setStyleName(m_picker->style()->nextButtonStyle());
        m_monthButton->setStyleName(m_picker->style()->monthButtonStyle());
        m_spacer->setPreferredSize(d->leftOffset(), 1);
    }

    void setDate(const QDate &date)
    {
        m_delegate->setDate(date);
        updateMonthButton();
    }

    void updateMonthButton()
    {
        d->formatCalendar.setDateTime(QDateTime(m_delegate->date()));
        QString text = d->locale.formatDateTime(d->formatCalendar, MLocale::DateYearAndMonth);
        if (d->locale.language() == QLatin1String("fi") && text.length() > 0)
            text[0] = text[0].toLower();
        m_monthButton->setText(text);
    }

protected:
    virtual MWidgetStyleContainer *createStyleContainer() const { return new MWidgetStyleContainer(); }

public:
    DatePicker *m_picker;             // 0x1c
    DatePickerPrivate *d;             // 0x20
    MStylableWidget *m_spacer;        // 0x24
    MButton *m_prevButton;            // 0x28
    MButton *m_nextButton;            // 0x2c
    MButton *m_monthButton;           // 0x30
    MonthGridDelegate *m_delegate;    // 0x34
};

// Two levels: years, and the months of a year. An internal id is year * 13, plus month + 1 for a month.
class MonthListModel : public QAbstractListModel    // sizeof 0x28
{
public:
    MonthListModel(const QDate &firstDay, int months, QObject *parent)
        : QAbstractListModel(parent), m_firstDay(firstDay), m_monthCount(months + 1),
          m_firstMonth(firstDay.month() - 1), m_yearCount(0), m_lastYearMonths(0)
    {
        m_yearCount = m_monthCount / 12;
        if (m_firstMonth > 0 || m_monthCount % 12 > 0) {
            if (m_monthCount % 12 == 0)
                m_yearCount--;
            int rest = m_monthCount - (12 - m_firstMonth) - m_yearCount * 12;
            if (rest > 0) {
                m_yearCount += 2;
                m_lastYearMonths = rest;
            } else {
                m_yearCount += 1;
                m_lastYearMonths = rest + 12;
            }
        }
    }
    virtual ~MonthListModel() {}

    virtual QModelIndex index(int row, int column, const QModelIndex &parent) const
    {
        if (!parent.isValid()) {
            if (row >= 0 && row < m_yearCount)
                return createIndex(row, column, row * 13);
        } else {
            qint64 year = parent.internalId() / 13;
            if (year == 0 && m_firstMonth > 0 && row >= 0 && row < 12)
                return createIndex(row, column, m_firstMonth + 1 + row + 1);
            if (row >= 0 && row < 12)
                return createIndex(row, column, int(year * 13 + row + 1));
        }
        return QModelIndex();
    }

    virtual QModelIndex parent(const QModelIndex &index) const
    {
        if (!index.isValid())
            return QModelIndex();
        qint64 year = index.internalId() / 13;
        if (index.internalId() - year * 13 == 0)
            return QModelIndex();
        return createIndex(int(year), 0, int(year * 13));
    }

    virtual int rowCount(const QModelIndex &parent) const
    {
        if (!parent.isValid())
            return m_yearCount;
        if (m_firstMonth > 0) {
            if (parent.internalId() == 0)
                return 11 - m_firstMonth;
            if (parent.internalId() / 13 == m_yearCount - 1)
                return m_lastYearMonths;
        }
        return 12;
    }

    virtual int columnCount(const QModelIndex &parent) const
    {
        Q_UNUSED(parent);
        return 1;
    }

    virtual QVariant data(const QModelIndex &index, int role) const
    {
        if (index.isValid()) {
            qint64 year = index.internalId() / 13;
            qint64 month = index.internalId() - year * 13 - 1;
            if (role == Qt::DisplayRole) {
                QVariant result;
                QString text;
                if (month == -1)
                    text = m_locale.formatDateTimeICU(QDateTime(m_firstDay.addMonths(year * 12)), QLatin1String("yyyy"));
                else
                    text = m_locale.formatDateTime(QDateTime(m_firstDay.addMonths(year * 12 - m_firstMonth + month)),
                                                   MLocale::DateYearAndMonth);
                if (m_locale.language() == QLatin1String("fi") && text.length() > 0)
                    text[0] = text[0].toLower();
                result.setValue(text);
                return result;
            } else if (role == Qt::WhatsThisRole) {
                QVariant result;
                if (month == -1)
                    result.setValue(m_firstDay.addMonths(year * 12));
                else
                    result.setValue(m_firstDay.addMonths(year * 12 - m_firstMonth + month));
                return result;
            }
        }
        return QVariant();
    }

private:
    QDate m_firstDay;       // 0x08
    int m_monthCount;       // 0x0c
    int m_firstMonth;       // 0x10
    int m_yearCount;        // 0x14
    int m_lastYearMonths;   // 0x18
    MLocale m_locale;       // 0x1c
};

class MonthListItem : public MBasicListItem
{
    Q_OBJECT

public:
    MonthListItem() {}
    virtual ~MonthListItem() {}

private:
    friend class ItemCreator;
};

class ItemCreator : public MAbstractCellCreator<MonthListItem>    // sizeof 0x1c
{
public:
    virtual ~ItemCreator() {}

    virtual void updateCell(const QModelIndex &index, MWidget *cell) const
    {
        MonthListItem *item = qobject_cast<MonthListItem*>(cell);
        if (!item)
            return;
        item->setStyleName(itemStyle);
        item->titleLabelWidget()->setStyleName(titleStyle);
        item->setTitle(index.data(Qt::DisplayRole).value<QString>());
    }

    QString itemStyle;     // 0x14
    QString titleStyle;    // 0x18
};

void DatePicker::monthSelected(const QModelIndex &index)
{
    QVariant data = index.data(Qt::WhatsThisRole);
    if (data.isValid()) {
        QDate date = data.toDate();
        scrollToDate(date.year(), date.month(), 1);
        monthDialog()->disappear();
    } else {
        monthSheetDone();
    }
}

QString DatePickerPrivate::weekDayName(int day)
{
    if (weekDayNames.contains(day))
        return *weekDayNames.object(day);
    QString name = locale.weekdayName(formatCalendar, day, MLocale::DateSymbolFormat, MLocale::DateSymbolAbbreviated);
    QString *cached = new QString(name);
#ifndef NON_MATCHING
    if (!weekDayNames.insert(day, cached))
        delete cached;
#else
    weekDayNames.insert(day, cached);
#endif
    return name;
}

void DatePicker::orientationChanged(const M::Orientation &orientation)
{
    Q_D(DatePicker);
    d->updateGridSize(orientation);
    updateContent();
}

void DatePickerPrivate::init()
{
    MonthGridWidget *first = new MonthGridWidget(q_ptr, this);
    MonthGridWidget *second = new MonthGridWidget(q_ptr, this);
    monthWidgets << first << second;
    canvas = new ScrollCanvas(monthWidgets, 0, NULL, NULL);

    QGraphicsGridLayout *layout = new QGraphicsGridLayout(q_ptr);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    q_ptr->setLayout(layout);
    layout->addItem(canvas, 0, 0);

    QObject::connect(canvas, SIGNAL(scrollingStarted()), q_ptr, SLOT(scrollingStarted()));
    QObject::connect(canvas, SIGNAL(scrollingStopped()), q_ptr, SLOT(scrollingStopped()));
    QObject::connect(canvas, SIGNAL(itemAboutToReappear(QGraphicsWidget*, bool)), q_ptr,
                     SLOT(itemAboutToReappear(QGraphicsWidget*, bool)));
    QObject::connect(canvas, SIGNAL(mousePressed(QGraphicsSceneMouseEvent*)), q_ptr,
                     SLOT(mousePressed(QGraphicsSceneMouseEvent*)));
    QObject::connect(canvas, SIGNAL(mouseMoved(QGraphicsSceneMouseEvent*)), q_ptr,
                     SLOT(mouseMoved(QGraphicsSceneMouseEvent*)));
    QObject::connect(canvas, SIGNAL(mouseReleased(QGraphicsSceneMouseEvent*)), q_ptr,
                     SLOT(mouseReleased(QGraphicsSceneMouseEvent*)));
    QObject::connect(canvas, SIGNAL(panGestureRecognized()), q_ptr, SLOT(panGestureRecognized()));
    QObject::connect(MApplication::activeWindow(), SIGNAL(orientationChanged(const M::Orientation&)), q_ptr,
                     SLOT(orientationChanged(const M::Orientation&)));
    QObject::connect(&locale, SIGNAL(localeSettingsChanged ()), q_ptr, SLOT(flushCache()), Qt::UniqueConnection);

    readCalendarDefaults();
    updateGridSize(orientation());

    MonthGridWidget *widget = dynamic_cast<MonthGridWidget*>(canvas->centerItem());
    if (widget)
        widget->setDate(currentMonth);
    else
        qWarning() << __PRETTY_FUNCTION__ << "widget is NULL";
}

void DatePicker::itemAboutToReappear(QGraphicsWidget *widget, bool fromLeft)
{
    Q_D(DatePicker);
    int months = fromLeft ? -1 : 1;
    if (d->textDirection == Qt::RightToLeft)
        months = -months;
    QDate date = d->currentMonth.addMonths(months);
    d->setCurrentMonth(date);
    MonthGridWidget *monthWidget = dynamic_cast<MonthGridWidget*>(widget);
    if (monthWidget) {
        monthWidget->setDate(date);
        monthWidget->m_delegate->clearPixmap();
    } else {
        qWarning() << __PRETTY_FUNCTION__ << "monthWidget is NULL";
    }
}

DatePicker::DatePicker(QGraphicsItem *parent, bool markToday)
    : MStylableWidget(parent), d_ptr(new DatePickerPrivate(this, QDate::currentDate(), MCalendar(), markToday))
{
    d_ptr->init();
}

void DatePicker::magnifierTimerExpired()
{
    Q_D(DatePicker);
    d->showMagnifier(d->pressedPoint, d->pressedText);
}

DatePicker::DatePicker(const QDate &date, const MCalendar &calendar, QGraphicsItem *parent, bool markToday)
    : MStylableWidget(parent), d_ptr(new DatePickerPrivate(this, date, calendar, markToday))
{
    d_ptr->init();
}

void DatePicker::monthSheetDone()
{
    MPannableViewport *viewport = qobject_cast<MPannableViewport*>(monthDialog()->centralWidget());
    if (viewport) {
        MList *list = qobject_cast<MList*>(viewport->widget());
        if (list) {
            QItemSelection selection = list->selectionModel()->selection();
            if (!selection.indexes().isEmpty()) {
                QModelIndex index = list->selectionModel()->selection().indexes().at(0);
                QVariant data = index.data(Qt::WhatsThisRole);
                if (data.isValid()) {
                    QDate date = data.toDate();
                    scrollToDate(date.year(), date.month(), 1);
                }
            }
        }
    }
    monthDialog()->disappear();
}

DatePickerPrivate::~DatePickerPrivate()
{
    deleteMonthSheet();
    delete highlighter;
    highlighter = NULL;
    delete magnifier;
}

void DatePicker::retranslateUi()
{
    Q_D(DatePicker);
    if (d) {
        flushCache();
        updateContent();
    }
}

void DatePicker::flushCache()
{
    Q_D(DatePicker);
    if (!d)
        return;
    d->locale = MLocale();
    connect(&d->locale, SIGNAL(localeSettingsChanged ()), this, SLOT(flushCache()), Qt::UniqueConnection);
    d->readCalendarDefaults();
    d->dayTexts.clear();
    d->weekNumbers.clear();
    d->weekDayNames.clear();
    d->deleteMonthSheet();
    d->updateMonthButtons();
}

void DatePicker::scrollToDate(int year, int month, int day)
{
    Q_D(DatePicker);
    if (d->scrolling)
        return;
    QDate date(year, month, day);
    d->setCurrentMonth(date);
    MonthGridWidget *widget = dynamic_cast<MonthGridWidget*>(d->canvas->centerItem());
    if (widget)
        widget->setDate(date);
    else
        qWarning() << __PRETTY_FUNCTION__ << "monthGridWidget is NULL";
    updateContent();
    QTimer::singleShot(0, this, SLOT(delayedNotifyHighlighter()));
    emit monthChanged(d->currentMonth.year(), d->currentMonth.month());
}

DatePickerPrivate::DatePickerPrivate(DatePicker *q, const QDate &date, const MCalendar &cal, bool today)
    : currentMonth(date.year(), date.month(), 1), earliestDay(1960, 1, 1), latestDay(2040, 12, 31), calendar(cal),
      formatCalendar(calendar), firstDayOfWeek(cal.firstDayOfWeek()), weekDayNamesVisible(true),
      weekNumbersVisible(true), canvas(NULL), scrolling(false), contentChanged(false),
      workingDays(cal.daysInWeek()), highlighter(NULL), markToday(today),
      textDirection(MLocale::directionForText(qtTrId("qtn_comm_appname_caln"))), workingDaysSet(false), q_ptr(q)
{
}

void DatePickerPrivate::updateMonthButtons()
{
    for (int i = 0; i < monthWidgets.count(); ++i)
        static_cast<MonthGridWidget*>(monthWidgets[i])->updateMonthButton();
}

void DatePicker::mouseMoved(QGraphicsSceneMouseEvent *event)
{
    Q_D(DatePicker);
    d->magnifierTimer.stop();
    if (d->isInsideGrid(event->pos().toPoint())) {
        if (!d->scrolling && d->magnifierVisible()) {
            QDate date = d->dateAtPoint(event->pos().toPoint());
            d->showMagnifier(d->centerPointForCell(d->pointToCell(event->pos().toPoint())), d->dayText(date));
        }
    } else {
        d->hideMagnifier();
    }
}

QString DatePickerPrivate::weekNumber(const QDate &date)
{
    if (weekNumbers.contains(date))
        return *weekNumbers.object(date);
    QString number = locale.formatDateTimeICU(QDateTime(date), "w");
    QString *cached = new QString(number);
#ifndef NON_MATCHING
    if (!weekNumbers.insert(date, cached))
        delete cached;
#else
    weekNumbers.insert(date, cached);
#endif
    return number;
}

void DatePicker::mousePressed(QGraphicsSceneMouseEvent *event)
{
    Q_D(DatePicker);
    QDate date = d->dateAtPoint(event->pos().toPoint());
    d->pressedPoint = d->centerPointForCell(d->pointToCell(event->pos().toPoint()));
    d->pressedText = d->dayText(date);
    connect(&d->magnifierTimer, SIGNAL(timeout()), this, SLOT(magnifierTimerExpired()), Qt::UniqueConnection);
    d->magnifierTimer.setSingleShot(true);
    d->magnifierTimer.start(250);
}

QString DatePickerPrivate::dayText(const QDate &date)
{
    if (dayTexts.contains(date))
        return *dayTexts.object(date);
    formatCalendar.setDateTime(QDateTime(date));
    QString text = locale.formatDateTimeICU(formatCalendar, "d");
    QString *cached = new QString(text);
#ifndef NON_MATCHING
    if (!dayTexts.insert(date, cached))
        delete cached;
#else
    dayTexts.insert(date, cached);
#endif
    return text;
}

void DatePicker::monthButtonClicked()
{
    Q_D(DatePicker);
    if (!monthDialog()->centralWidget()) {
        MBasicSheetHeader *header = new MBasicSheetHeader(d->monthSheet);
        header->setNegativeAction(new QAction(qtTrId("qtn_comm_cancel"), header));
        connect(header->negativeAction(), SIGNAL(triggered()), this, SLOT(monthSheetCanceled()));
        d->monthSheet->setHeaderWidget(header);
        d->monthSheet->setStyleName(style()->monthDialogSheetStyle());
        header->setStyleName(style()->monthDialogSheetHeaderStyle());

        MPannableViewport *viewport = new MPannableViewport(monthDialog());
        int months = DatePickerPrivate::monthsBetween(d->earliestDay, d->latestDay);
        MList *list = new MList(viewport);
        list->setStyleName(style()->monthDialogListStyle());
        MonthListModel *model = new MonthListModel(d->earliestDay, months, list);
        model->setParent(list);
        QItemSelectionModel *selectionModel = new QItemSelectionModel(model);
        list->setItemModel(model);
        list->setSelectionModel(selectionModel);
        list->setSelectionMode(MList::SingleSelection);
        ItemCreator *creator = new ItemCreator();
        creator->itemStyle = style()->monthDialogListItemStyle();
        creator->titleStyle = style()->monthDialogListItemTitleStyle();
        list->setCellCreator(creator);
        list->setShowGroups(true);
        list->setIndexDisplayMode(MList::Floating);
        connect(list, SIGNAL(itemClicked(const QModelIndex&)), this, SLOT(monthSelected(const QModelIndex&)));
        viewport->setWidget(list);
        viewport->setAcceptGesturesFromAnyDirection(true);
        monthDialog()->setCentralWidget(viewport);
    }
    monthDialog()->appear();

    MPannableViewport *viewport = qobject_cast<MPannableViewport*>(monthDialog()->centralWidget());
    if (!viewport)
        return;
    MList *list = qobject_cast<MList*>(viewport->widget());
    if (!list)
        return;
    int row = d->currentMonth.month() - 1;
    int year = d->currentMonth.year() - d->earliestDay.year();
    if (year == 0)
        row -= d->earliestDay.month();
    else if (year < 0)
        year = 0;
    if (row < 0)
        row = 0;
    QModelIndex yearIndex = list->itemModel()->index(year, 0);
    QModelIndex index = list->itemModel()->index(row, 0, yearIndex);
    list->scrollTo(index, MList::PositionAtCenterHint);
    list->selectionModel()->clearSelection();
    list->selectionModel()->select(index, QItemSelectionModel::Select);
}

QPoint DatePickerPrivate::centerPointForCell(const QPoint &cell) const
{
    int x = leftOffset() + cell.x() * cellWidth() + cellWidth() / 2;
    int y = dayNameCellHeight() + cell.y() * cellHeight() + cellHeight() / 2;
    MonthGridWidget *widget = dynamic_cast<MonthGridWidget*>(canvas->centerItem());
#ifndef NON_MATCHING
    MonthGridDelegate *delegate = widget->m_delegate;
#else
    MonthGridDelegate *delegate = widget ? widget->m_delegate : 0;
#endif
    if (delegate)
        return canvas->mapFromItem(delegate, QPointF(x, y)).toPoint();
    qWarning() << __PRETTY_FUNCTION__ << "delegate is NULL. Coordintes are returned without mapping";
    return QPoint(x, y);
}

void DatePicker::mouseReleased(QGraphicsSceneMouseEvent *event)
{
    Q_D(DatePicker);
    d->magnifierTimer.stop();
    if (d->scrolling)
        return;
    d->hideMagnifier();
    if (!d->isInsideGrid(event->pos().toPoint()))
        return;
    QDate date = d->dateAtPoint(event->pos().toPoint());
    setSelectedDay(date);
    if (d->selectedDay != date)
        return;

    if ((d->selectedDay.month() < d->currentMonth.month() && d->selectedDay.year() == d->currentMonth.year())
        || d->selectedDay.year() < d->currentMonth.year()) {
        if (d->textDirection == Qt::RightToLeft)
            nextMonth();
        else
            prevMonth();
    } else if ((d->selectedDay.month() > d->currentMonth.month() && d->selectedDay.year() == d->currentMonth.year())
               || d->selectedDay.year() > d->currentMonth.year()) {
        if (d->textDirection == Qt::RightToLeft)
            prevMonth();
        else
            nextMonth();
    }
    updateContent();
    emit daySelected(d->selectedDay.year(), d->selectedDay.month(), d->selectedDay.day());
}

QPoint DatePickerPrivate::pointToCell(const QPoint &point) const
{
    MonthGridWidget *widget = dynamic_cast<MonthGridWidget*>(canvas->centerItem());
#ifndef NON_MATCHING
    MonthGridDelegate *delegate = widget->m_delegate;
#else
    MonthGridDelegate *delegate = widget ? widget->m_delegate : 0;
#endif
    int row = 0;
    int column = 0;
    if (delegate) {
        QPointF pos = delegate->mapFromItem(canvas, point);
        row = (pos.y() - dayNameCellHeight()) / cellHeight();
        column = (pos.x() - leftOffset()) / cellWidth();
    } else {
        qWarning() << __PRETTY_FUNCTION__ << "delegate is NULL. Row and Col are 0";
    }
    return QPoint(column, row);
}

QDate DatePickerPrivate::dateAtPoint(const QPoint &point) const
{
    QPoint cell = pointToCell(point);
    int column = cell.x();
    if (textDirection == Qt::RightToLeft)
        column = calendar.daysInWeek() - (column + 1);
    int days = cell.y() * calendar.daysInWeek() + column;
    return firstVisibleDate(currentMonth).addDays(days);
}

uint qHash(const QDate &date)
{
    return qHash(date.toString());
}

void DatePickerPrivate::readCalendarDefaults()
{
    Q_Q(DatePicker);
    MCalendar localeCalendar(locale);
    q->setFirstDayOfWeek(localeCalendar.firstDayOfWeek());
    if (!workingDaysSet) {
        int days = 0;
        for (int day = 1; day < localeCalendar.daysInWeek() + 1; ++day) {
            int bit = 1 << (day - 1);
            if (localeCalendar.getDayOfWeekType(MLocale::Weekday(day)) == MCalendar::WorkingDay)
                days |= bit;
            else
                days &= ~bit;
        }
        setWorkingDays(days);
    }
}

void DatePickerPrivate::setWorkingDay(int day, bool working)
{
    workingDays.setBit(day, working);
}

void DatePickerPrivate::updateGridSize(const M::Orientation &orientation)
{
    Q_UNUSED(orientation);
    QSizeF size(leftOffset() + cellWidth() * calendar.daysInWeek(), dayNameCellHeight() + cellHeight() * 6);
    foreach (QGraphicsWidget *widget, monthWidgets) {
        MonthGridWidget *monthWidget = static_cast<MonthGridWidget*>(widget);
        monthWidget->m_delegate->setPreferredSize(size);
        monthWidget->m_delegate->setMinimumSize(size);
        monthWidget->m_delegate->setMaximumSize(size);
    }
    if (monthWidgets.count() > 0)
        monthWidgets[0]->preferredSize();
    canvas->updateGeometry();
}

void DatePicker::setWorkingDay(int day, bool working)
{
    Q_D(DatePicker);
    d->workingDays.setBit(day, working);
    d->workingDaysSet = true;
    updateContent();
}

void DatePicker::setWorkingDays(int days)
{
    Q_D(DatePicker);
    d->setWorkingDays(days);
    d->workingDaysSet = true;
    updateContent();
}

void DatePicker::scrollingStarted()
{
    Q_D(DatePicker);
    d->scrolling = true;
    d->magnifierTimer.stop();
    d->hideMagnifier();
    for (int i = 0; i < d->monthWidgets.count(); ++i)
        static_cast<MonthGridWidget*>(d->monthWidgets[i])->m_monthButton->setEnabled(false);
}

void DatePicker::scrollingStopped()
{
    Q_D(DatePicker);
    d->scrolling = false;
    for (int i = 0; i < d->monthWidgets.count(); ++i)
        static_cast<MonthGridWidget*>(d->monthWidgets[i])->m_monthButton->setEnabled(true);
    emit monthChanged(d->currentMonth.year(), d->currentMonth.month());
    QTimer::singleShot(0, this, SLOT(delayedNotifyHighlighter()));
}

void DatePickerPrivate::setWorkingDays(int days)
{
    for (int i = 0; i < calendar.daysInWeek(); ++i)
        workingDays.setBit(i, (days >> i) & 1);
}

void DatePicker::applyStyle()
{
    Q_D(DatePicker);
    for (int i = 0; i < d->monthWidgets.count(); ++i)
        static_cast<MonthGridWidget*>(d->monthWidgets[i])->applyStyle();
    if (d->magnifier)
        d->magnifier->setStyleName(style()->magnifierStyle());
    MStylableWidget::applyStyle();
}

void DatePickerPrivate::setCurrentMonth(const QDate &date)
{
    currentMonth = date;
    int direction = ScrollCanvas::NoPanning;
    bool prevAllowed = false;
    if (earliestDay <= date.addMonths(-1)) {
        direction |= ScrollCanvas::LeftPanning;
        prevAllowed = true;
    }
    bool nextAllowed = false;
    if (latestDay >= date.addMonths(1)) {
        direction |= ScrollCanvas::RightPanning;
        nextAllowed = true;
    }
    canvas->setPanningDirection(ScrollCanvas::PanningDirection(direction));
    for (int i = 0; i < monthWidgets.count(); ++i) {
        MonthGridWidget *widget = static_cast<MonthGridWidget*>(monthWidgets[i]);
        widget->m_prevButton->setEnabled(prevAllowed);
        widget->m_nextButton->setEnabled(nextAllowed);
    }
}

void DatePickerPrivate::notifyHighlighter()
{
    if (highlighter) {
        QDate first = firstVisibleDate(currentMonth);
        QDate last = first.addDays(calendar.daysInWeek() * 6);
        highlighter->visibleDatesChanged(first, last);
    }
}

QDate DatePicker::firstVisibleDate() const
{
    Q_D(const DatePicker);
    return d->firstVisibleDate(d->currentMonth);
}

void DatePicker::delayedNotifyHighlighter()
{
    Q_D(DatePicker);
    d->notifyHighlighter();
    updateContent();
}

QDate DatePickerPrivate::firstVisibleDate(const QDate &date) const
{
    QDate first = date;
    first.setDate(first.year(), first.month(), 1);
    int days = first.dayOfWeek() - firstDayOfWeek;
    if (days <= 0)
        days += calendar.daysInWeek();
    first = first.addMonths(-1);
    int day = first.daysInMonth() + 1 - days;
    first.setDate(first.year(), first.month(), day);
    return first;
}

void DatePickerPrivate::showMagnifier(const QPoint &point, const QString &text)
{
    Q_Q(DatePicker);
    canvas->setPanningEnabled(false);
    if (!magnifier) {
        magnifier = new MLabel(q);
        magnifier->setStyleName(q->style()->magnifierStyle());
        magnifier->setAlignment(Qt::AlignCenter);
    }
    magnifier->setText(text);
    int x = point.x() - magnifier->preferredSize().width() / 2;
    int y = point.y() - magnifier->preferredSize().height() - cellHeight() / 2;
    magnifier->setPos(q->mapFromItem(canvas->centerItem(), QPointF(x, y)));
}

void DatePickerPrivate::hideMagnifier()
{
    Q_Q(DatePicker);
    if (magnifier) {
        delete magnifier;
        q->updateContent();
        canvas->setPanningEnabled(true);
    }
}

int DatePickerPrivate::cellWidth() const
{
    Q_Q(const DatePicker);
    return q->style()->cellWidth();
}

int DatePickerPrivate::cellHeight() const
{
    Q_Q(const DatePicker);
    return q->style()->cellHeight();
}

bool DatePickerPrivate::isInsideGrid(const QPoint &point) const
{
    QGraphicsWidget *widget = canvas->centerItem();
    QPointF pos = canvas->mapToItem(widget, point);
    return !(pos.x() < leftOffset() || pos.x() >= widget->size().width() || pos.y() < dayNameCellHeight()
             || pos.y() >= widget->size().height());
}

int DatePickerPrivate::leftOffset() const
{
    Q_Q(const DatePicker);
    if (weekNumbersVisible && orientation() == M::Landscape)
        return q->style()->weekNumberCellWidth();
    return q->style()->leftOffset();
}

int DatePickerPrivate::dayNameCellHeight() const
{
    Q_Q(const DatePicker);
    return weekDayNamesVisible ? q->style()->dayNameCellHeight() : 0;
}

M::Orientation DatePickerPrivate::orientation() const
{
    if (MApplication::activeApplicationWindow() && MApplication::activeApplicationWindow()->sceneManager())
        return MApplication::activeApplicationWindow()->sceneManager()->orientation();
    return M::Portrait;
}

DatePicker::~DatePicker()
{
    delete d_ptr;
    d_ptr = NULL;
}

int DatePickerPrivate::monthsBetween(const QDate &first, const QDate &last)
{
    if (first.isValid() && last.isValid())
        return (last.year() - first.year()) * 12 + last.month() - first.month();
    return 0;
}

void DatePicker::setSelectedDay(int year, int month, int day)
{
    setSelectedDay(QDate(year, month, day));
}

void DatePicker::setSelectedDay(const QDate &date)
{
    Q_D(DatePicker);
    if (d->selectedDay == date)
        return;
    if (d->earliestDay.isValid() && date < d->earliestDay)
        return;
    if (d->latestDay.isValid() && date > d->latestDay)
        return;
    d->selectedDay = date;
    updateContent();
}

void DatePicker::setEarliestAllowedDay(int year, int month, int day)
{
    Q_D(DatePicker);
    QDate date(year, month, day);
    if (date.isValid())
        d->earliestDay = date;
}

void DatePicker::setLatestAllowedDay(int year, int month, int day)
{
    Q_D(DatePicker);
    QDate date(year, month, day);
    if (date.isValid())
        d->latestDay = date;
}

void DatePicker::monthSheetCanceled()
{
    monthDialog()->disappear();
}

MSheet *DatePicker::monthDialog()
{
    Q_D(DatePicker);
    if (!d->monthSheet) {
        d->monthSheet = new MSheet;
        d->monthSheet->setCentralWidget(NULL);
    }
    return d->monthSheet;
}

void DatePicker::resizeEvent(QGraphicsSceneResizeEvent *event)
{
    MStylableWidget::resizeEvent(event);
    updateContent();
}

void DatePicker::setFirstDayOfWeek(int day)
{
    Q_D(DatePicker);
    d->firstDayOfWeek = day;
    updateContent();
}

void DatePicker::updateContent()
{
    Q_D(DatePicker);
    d->contentChanged = true;
    delayedUpdate();
}

void DatePicker::delayedUpdate()
{
    Q_D(DatePicker);
    if (d->contentChanged) {
        d->clearCenterWidget();
        update();
    }
}

void DatePickerPrivate::clearCenterWidget()
{
    if (canvas) {
        MonthGridWidget *widget = dynamic_cast<MonthGridWidget*>(canvas->centerItem());
        if (widget)
            widget->m_delegate->clearPixmap();
    }
}

QDate DatePicker::currentMonth() const
{
    Q_D(const DatePicker);
    return QDate(d->currentMonth.year(), d->currentMonth.month(), 1);
}

bool DatePickerPrivate::magnifierVisible() const
{
    return magnifier != NULL;
}

void DatePickerPrivate::deleteMonthSheet()
{
    delete monthSheet;
}

int DatePicker::firstDayOfWeek() const
{
    Q_D(const DatePicker);
    return d->firstDayOfWeek;
}

bool DatePicker::workingDay(int day) const
{
    Q_D(const DatePicker);
    return d->workingDays.testBit(day);
}

QDate DatePicker::selectedDay() const
{
    Q_D(const DatePicker);
    return d->selectedDay;
}

bool DatePicker::weekDayNamesVisible()
{
    Q_D(DatePicker);
    return d->weekDayNamesVisible;
}

void DatePicker::setWeekDayNamesVisible(bool visible)
{
    Q_D(DatePicker);
    d->weekDayNamesVisible = visible;
}

bool DatePicker::weekNumbersVisible()
{
    Q_D(DatePicker);
    return d->weekNumbersVisible;
}

void DatePicker::setWeekNumbersVisible(bool visible)
{
    Q_D(DatePicker);
    d->weekNumbersVisible = visible;
}

void DatePicker::hideMonthDialog()
{
    Q_D(DatePicker);
    if (d->monthSheet)
        d->monthSheet->disappear();
}

void DatePicker::prevMonth()
{
    Q_D(DatePicker);
    d->canvas->scrollHorizontally(true, true);
}

void DatePicker::nextMonth()
{
    Q_D(DatePicker);
    d->canvas->scrollHorizontally(false, true);
}

void DatePicker::panGestureRecognized()
{
    Q_D(DatePicker);
    d->magnifierTimer.stop();
    d->hideMagnifier();
}

void DatePicker::setHighlighter(DatePickerHighlighter *highlighter)
{
    Q_D(DatePicker);
    d->highlighter = highlighter;
    QTimer::singleShot(0, this, SLOT(delayedNotifyHighlighter()));
}

#include "datepicker.moc"
