#include "timezoneview.h"
#include "settings.h"
#include "textid.h"
#include "timezonemodel.h"
#include "titlewidget.h"
#include <MBasicSheetHeader>
#include <MInputMethodState>
#include <mlabelstyle.h>
#include <MList>
#include <MListFilter>
#include <MPannableViewport>
#include <MSortFilterProxyModel>
#include <MStylableWidget>
#include <MTextEdit>
#include <MTheme>
#include <QAction>
#include <QDebug>
#include <QGraphicsLinearLayout>
#include <QTimer>

TimeZoneView::TimeZoneView() :
    listInitialized(false)
{
    initWidget();
}

TimeZoneView::~TimeZoneView()
{
}

void TimeZoneView::initWidget()
{
    setStyleName("Inverted");
    QGraphicsWidget *container = new QGraphicsWidget;
    QGraphicsLinearLayout *layout = new QGraphicsLinearLayout(Qt::Vertical);
    layout->setContentsMargins(0, 0, 0, 0);
    container->setLayout(layout);
    MPannableViewport *viewport = new MPannableViewport;

    TitleWidget *title = new TitleWidget(qtTrId(QtnCommSettingsTimeZone));
    layout->addItem(title);

    MStylableWidget *spacer = new MStylableWidget;
    spacer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    spacer->setStyleName("CommonSmallSpacer");
    layout->addItem(spacer);

    list = new MList;
    list->setObjectName("TimeZoneViewMList");
    list->setStyleName("CommonListInverted");
    itemCreator = new TimezoneContentItemCreator;
    list->setCellCreator(itemCreator);
    list->setSelectionMode(MList::SingleSelection);
    TimeZoneModel *model = TimeZoneModel::instance();
    list->setShowGroups(true);
    model->setGrouped(true);
    layout->addItem(list);

    viewport->setWidget(container);
    setCentralWidget(viewport);
    addHeader();
    connect(list, SIGNAL(itemClicked (QModelIndex)), this, SLOT(onItemClicked (QModelIndex)));
    connect(list->filtering()->editor(), SIGNAL(returnPressed()), this, SLOT(hideVKB()));
}

void TimeZoneView::scrollToSelected()
{
    QModelIndex index = indexOfCurrentTimeZone();
    if (index.isValid()) {
        list->scrollTo(index, MList::PositionAtTopHint);
        selectItem(index);
        list->setFocus();
        setDoneButtonEnabled(false);
    } else {
        qWarning() << "unknown timezone to scroll to";
    }
}

void TimeZoneView::liveFilteringTextChangedSlot()
{
    if (list->filtering()->editor()->text() == "" && list->filtering()->editor()->isOnDisplay()) {
        QTimer::singleShot(1500, this, SLOT(hideEmptyTextEdit()));
    } else if (list->filtering()->editor()->text() != "" && !list->filtering()->editor()->isOnDisplay()) {
        showTextEdit(true);
    }

    itemCreator->highlightText = list->filtering()->editor()->text();
    itemCreator->highlightText.replace(QString("\\+"), QString("+"));
    list->filtering()->proxy()->invalidate();

    TimeZoneModel *model = qobject_cast<TimeZoneModel *>(list->itemModel());
    if (model) {
        model->updateData(list->firstVisibleItem(), list->lastVisibleItem());
    }

    QModelIndex index = TimeZoneModel::instance()->getIndex(selectedTimezone);
    if (index.isValid()) {
        QModelIndex proxyIndex = translateModelIndex(index);
        if (proxyIndex.isValid()) {
            list->selectItem(proxyIndex);
        }
    }
}

QModelIndex TimeZoneView::indexOfCurrentTimeZone() const
{
    QString timezone = Settings::instance()->getTimezone();
    QModelIndex index = TimeZoneModel::instance()->getIndex(timezone);
    if (index.isValid()) {
        return translateModelIndex(index);
    }
    return QModelIndex();
}

QModelIndex TimeZoneView::translateModelIndex(const QModelIndex &index) const
{
    const QAbstractItemModel *target = index.model();
    QList<const MSortFilterProxyModel *> proxies;
    const QAbstractItemModel *model = list->itemModel();
    for (int i = 0; i < 3; i++) {
        if (model == target) {
            break;
        }
        const MSortFilterProxyModel *proxy = qobject_cast<const MSortFilterProxyModel *>(model);
        if (!proxy) {
            break;
        }
        proxies.append(proxy);
        model = proxy->sourceModel();
    }
    if (model != target) {
        qWarning() << "original timezone model not found in proxy chain";
        return QModelIndex();
    }
    if (proxies.isEmpty()) {
        return index;
    }

    QModelIndex result = index;
    for (int i = proxies.count() - 1; i >= 0; i--) {
        result = proxies[i]->mapFromSource(result);
    }
    return result;
}

TimezoneContentItemCreator::TimezoneContentItemCreator()
{
    const MLabelStyle *style = qobject_cast<const MLabelStyle *>(MTheme::style("MLabelStyle", "CommonSingleTitleAccented"));
    if (style) {
        highlightStyle = "<style> hi { color: " + style->color().name()
                         + "; font-weight: bold; text-decoration: underline; } </style>";
    }
}

TimezoneContentItemCreator::~TimezoneContentItemCreator()
{
}

void TimezoneContentItemCreator::updateCell(const QModelIndex &index, MWidget *cell) const
{
    if (cell && index.isValid()) {
        TimeZoneCell *timezoneCell = qobject_cast<TimeZoneCell *>(cell);
        if (timezoneCell) {
            QVariant data = index.data();
            QStringList row = data.toStringList();
            timezoneCell->setTitle(formatText(row[0]));
            timezoneCell->setSubtitle(formatText(row[1]));
        }
    }
}

void TimeZoneView::hideVKB()
{
    MInputMethodState::closeSoftwareInputPanel();
    hideEmptyTextEdit();
    list->setFocus();
}

void TimeZoneView::hideEmptyTextEdit()
{
    if (list->filtering()->enabled() && list->filtering()->editor()->text() == "") {
        showTextEdit(false);
    }
}

QString TimezoneContentItemCreator::formatText(QString text) const
{
    if (highlightText.isEmpty()) {
        return text;
    }
    QString result = text;
    int position = result.indexOf(highlightText, 0, Qt::CaseInsensitive);
    if (position != -1) {
        result.insert(position + highlightText.length(), QString("</hi>"));
        result.insert(position, QString("<hi>"));
        result = highlightStyle + result;
    }
    return result;
}

void TimeZoneView::dismissEvent(MDismissEvent *)
{
    showTextEdit(false);
    listInitialized = false;
}

void TimeZoneView::filteringVKBSlot()
{
    if (!list->filtering()->editor()->isOnDisplay()) {
        showTextEdit(true);
        list->filtering()->editor()->setFocus();
    }
}

void TimeZoneView::retranslateUi()
{
    showTextEdit(false);
    TitleWidget *title = dynamic_cast<TitleWidget *>(getLayout()->itemAt(0));
    if (title) {
        title->setText(qtTrId(QtnCommSettingsTimeZone));
    }
    MBasicSheetHeader *header = qobject_cast<MBasicSheetHeader *>(headerWidget());
    if (header) {
        header->positiveAction()->setText(qtTrId("qtn_comm_command_done"));
        header->negativeAction()->setText(qtTrId("qtn_comm_cancel"));
    }
}

void TimeZoneView::showTextEdit(bool show)
{
    MTextEdit *editor = list->filtering()->editor();
    QGraphicsLinearLayout *layout = getLayout();
    if (!layout) {
        return;
    }
    MTextEdit *shown = dynamic_cast<MTextEdit *>(layout->itemAt(1));
    if (show && !shown) {
        editor->setVisible(true);
        layout->insertItem(1, editor);
        list->setLayoutPosition(M::TopCenterPosition);
    } else if (!show && shown) {
        list->setFocus();
        editor->setVisible(false);
        layout->removeAt(1);
        editor->setText("");
    }
}

void TimeZoneView::onItemClicked(const QModelIndex &index)
{
    QString timezone = index.data(TimeZoneModel::TimezoneRole).toString();
    if (!(selectedTimezone == timezone)) {
        selectedTimezone = timezone;
        setDoneButtonEnabled(true);
    }
}

void TimeZoneView::selectItem(const QModelIndex &index)
{
    selectedTimezone = index.data(TimeZoneModel::TimezoneRole).toString();
    list->selectItem(index);
}

MWidget *TimezoneContentItemCreator::createCell(const QModelIndex &index, MWidgetRecycler &recycler) const
{
    TimeZoneCell *cell = dynamic_cast<TimeZoneCell *>(recycler.take(TimeZoneCell::staticMetaObject.className()));
    if (!cell) {
        cell = new TimeZoneCell;
        cell->setLayoutPosition(M::CenterPosition);
    }
    updateCell(index, cell);
    return cell;
}

void TimeZoneView::acceptTimeZone()
{
    if (!selectedTimezone.isEmpty()) {
        itemAcceptedSlot();
    }
    dismiss();
}

void TimeZoneView::itemAcceptedSlot()
{
    qDebug("Selected timezone to set: %s", qPrintable(selectedTimezone));
    if (!Settings::instance()->setTimezone(selectedTimezone)) {
        qWarning("Could not set timezone.");
    }
}

void TimeZoneView::addHeader()
{
    MBasicSheetHeader *header = new MBasicSheetHeader;
    header->setStyleName("Inverted");
    header->setNegativeAction(new QAction(qtTrId("qtn_comm_cancel"), header));
    QAction *done = new QAction(qtTrId("qtn_comm_command_done"), header);
    done->setEnabled(false);
    header->setPositiveAction(done);
    connect(header->negativeAction(), SIGNAL(triggered()), this, SLOT(dismiss()));
    connect(header->positiveAction(), SIGNAL(triggered()), this, SLOT(acceptTimeZone()));
    setHeaderWidget(header);

    list->setItemModel(TimeZoneModel::instance());
    list->setIndexDisplayMode(MList::Auto);
    MListFilter *filter = list->filtering();
    filter->setEnabled(true);
    filter->setFilterRole(TimeZoneModel::FilterRole);
    filter->setFilterMode(MListFilter::FilterAsSubstring);
    filter->editor()->setVisible(false);
    connect(filter, SIGNAL(listPannedUpFromTop()), this, SLOT(filteringVKBSlot()));
    connect(filter->editor(), SIGNAL(textChanged()), this, SLOT(liveFilteringTextChangedSlot()));
    connect(this, SIGNAL(displayEntered()), this, SLOT(displayEnteredSlot()));
}

QGraphicsLinearLayout *TimeZoneView::getLayout()
{
    MPannableViewport *viewport = dynamic_cast<MPannableViewport *>(centralWidget());
    if (viewport) {
        return dynamic_cast<QGraphicsLinearLayout *>(viewport->widget()->layout());
    }
    return 0;
}

void TimeZoneView::setDoneButtonEnabled(bool enabled)
{
    MBasicSheetHeader *header = qobject_cast<MBasicSheetHeader *>(headerWidget());
    if (header) {
        QAction *done = header->positiveAction();
        if (done) {
            done->setEnabled(enabled);
        }
    }
}

void TimeZoneView::displayEnteredSlot()
{
    if (!listInitialized) {
        QTimer::singleShot(1, this, SLOT(scrollToSelected()));
        listInitialized = true;
    }
}

QString TimeZoneView::title() const
{
    return qtTrId(QtnCommSettingsTimeZone);
}
