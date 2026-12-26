#include "regionview.h"
#include "businesslogic.h"
#include "regionmodel.h"
#include "textid.h"
#include "titlewidget.h"
#include <MBasicSheetHeader>
#include <MInputMethodState>
#include <mlabelstyle.h>
#include <MList>
#include <MListFilter>
#include <MPannableViewport>
#include <MSortFilterProxyModel>
#include <MTextEdit>
#include <MTheme>
#include <MWidgetCreator>
#include <QAction>
#include <QGraphicsLinearLayout>
#include <QItemSelectionModel>
#include <QTimer>

M_REGISTER_WIDGET_NO_CREATE(RegionView)

MWidget *RegionContentHeaderCreator::createCell(const QModelIndex &index, MWidgetRecycler &recycler) const
{
    RegionHeaderCell *cell =
        dynamic_cast<RegionHeaderCell *>(recycler.take(RegionHeaderCell::staticMetaObject.className()));
    if (!cell) {
        cell = new RegionHeaderCell;
        cell->setLayoutPosition(M::CenterPosition);
    }
    updateCell(index, cell);
    return cell;
}

MWidget *RegionContentItemCreator::createCell(const QModelIndex &index, MWidgetRecycler &recycler) const
{
    RegionCell *cell = dynamic_cast<RegionCell *>(recycler.take(RegionCell::staticMetaObject.className()));
    if (!cell) {
        cell = new RegionCell;
        cell->setLayoutPosition(M::CenterPosition);
    }
    updateCell(index, cell);
    return cell;
}

RegionView::RegionView() :
    unused(-1),
    selectionPending(false),
    listInitialized(false),
    regionAccepted(false)
{
    initWidget();
}

RegionView::~RegionView()
{
}

void RegionView::initWidget()
{
    QGraphicsLinearLayout *layout = new QGraphicsLinearLayout(Qt::Vertical);
    QGraphicsWidget *container = new QGraphicsWidget;
    container->setLayout(layout);
    MPannableViewport *viewport = new MPannableViewport;
    viewport->setObjectName("pannableViewport");
    setStyleName("Inverted");
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    container->setContentsMargins(0, 0, 0, 0);
    viewport->setContentsMargins(0, 0, 0, 0);

    TitleWidget *title = new TitleWidget(qtTrId(TextId::RegionViewTitle));
    layout->addItem(title);

    list = new MList;
    list->setContentsMargins(0, 0, 0, 0);
    list->setObjectName("RegionViewMList");
    list->setStyleName("CommonListInverted");
    RegionContentItemCreator *itemCreator = new RegionContentItemCreator;
    list->setCellCreator(itemCreator);
    RegionContentHeaderCreator *headerCreator = new RegionContentHeaderCreator();
    list->setHeaderCreator(headerCreator);
    list->setSelectionMode(MList::SingleSelection);
    RegionModel *model = RegionModel::instance();
    model->setGrouped(true);
    list->setItemModel(model);

    list->filtering()->setEnabled(true);
    list->filtering()->setFilterRole(Qt::DecorationRole);
    list->filtering()->setFilterMode(MListFilter::FilterAsSubstring);
    list->setShowGroups(true);
    list->filtering()->editor()->setVisible(false);
    connect(list, SIGNAL(panningStarted()), this, SLOT(hideEmptyTextEdit()));
    connect(list->filtering(), SIGNAL(listPannedUpFromTop()), this, SLOT(filteringVKB()));
    connect(list->filtering()->editor(), SIGNAL(textChanged()), this, SLOT(liveFilteringTextChanged()));
    connect(list->filtering()->editor(), SIGNAL(returnPressed()), this, SLOT(hideVKB()));

    layout->addItem(list);
    viewport->setWidget(container);
    setCentralWidget(viewport);
    connect(this, SIGNAL(displayEntered()), this, SLOT(displayEnteredSlot()));
    addHeader();
    connect(list, SIGNAL(itemClicked (QModelIndex)), this, SLOT(onItemClicked (QModelIndex)));
    list->setIndexDisplayMode(MList::Floating);
}

void RegionView::hideVKB()
{
    MInputMethodState::closeSoftwareInputPanel();
    list->setFocus();
    hideEmptyTextEdit();
}

void RegionView::hideEmptyTextEdit()
{
    if (list->filtering()->enabled() && list->filtering()->editor()->text() == "") {
        showTextEdit(false);
    }
}

RegionContentItemCreator::RegionContentItemCreator()
{
    const MLabelStyle *style = qobject_cast<const MLabelStyle *>(MTheme::style("MLabelStyle", "CommonSingleTitleAccented"));
    if (style) {
        highlightStyle = "<style> hi { color: " + style->color().name()
                         + "; font-weight: bold; text-decoration: underline; } </style>";
    }
}

void RegionContentItemCreator::updateCell(const QModelIndex &index, MWidget *cell) const
{
    if (cell && index.isValid()) {
        RegionCell *regionCell = qobject_cast<RegionCell *>(cell);
        if (regionCell) {
            QVariant data = index.data();
            QStringList row = data.toStringList();
            if (highlightText == "") {
                regionCell->setTitle(row[0]);
            } else {
                QString title = row[0];
                int position = title.indexOf(highlightText, 0, Qt::CaseInsensitive);
                if (position != -1) {
                    title.insert(position + highlightText.length(), QString("</hi>"));
                    title.insert(position, QString("<hi>"));
                }
                regionCell->setTitle(highlightStyle + title);
            }
        }
    }
}

void RegionView::liveFilteringTextChanged()
{
    if (list->filtering()->editor()->text() == "" && list->filtering()->editor()->isOnDisplay()) {
        QTimer::singleShot(1500, this, SLOT(hideEmptyTextEdit()));
    } else if (list->filtering()->editor()->text() != "" && !list->filtering()->editor()->isOnDisplay()) {
        showTextEdit(true);
    }

    RegionContentItemCreator *creator =
        static_cast<RegionContentItemCreator *>(const_cast<MCellCreator *>(list->cellCreator()));
    creator->setHighlightText(list->filtering()->editor()->text());
    list->filtering()->proxy()->invalidate();

    RegionModel *model = qobject_cast<RegionModel *>(list->itemModel());
    if (model) {
        model->updateData(list->firstVisibleItem(), list->lastVisibleItem());
    }
    callSelectCurrentRegion();
}

void RegionView::retranslateUi()
{
    showTextEdit(false);
    initListView();
    TitleWidget *title = dynamic_cast<TitleWidget *>(getLayout()->itemAt(0));
    if (title) {
        title->setTitle(qtTrId(TextId::RegionViewTitle));
    }
    MBasicSheetHeader *header = qobject_cast<MBasicSheetHeader *>(headerWidget());
    if (header) {
        header->positiveAction()->setText(qtTrId("qtn_comm_command_done"));
        header->negativeAction()->setText(qtTrId("qtn_comm_cancel"));
    }
}

void RegionView::filteringVKB()
{
    if (!list->filtering()->editor()->isOnDisplay()) {
        showTextEdit(true);
        list->filtering()->editor()->setFocus();
    }
}

void RegionView::dismissEvent(MDismissEvent *)
{
    if (regionAccepted) {
        RegionModel::instance()->disableRetranslate(false);
        RegionModel::instance()->retranslateList();
        regionAccepted = false;
    }
    showTextEdit(false);
    listInitialized = false;
}

void RegionView::showTextEdit(bool show)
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
        callSelectCurrentRegion();
    }
}

void RegionView::addHeader()
{
    MBasicSheetHeader *header = new MBasicSheetHeader;
    header->setStyleName("Inverted");
    header->setNegativeAction(new QAction(qtTrId("qtn_comm_cancel"), header));
    QAction *done = new QAction(qtTrId("qtn_comm_command_done"), header);
    done->setEnabled(false);
    header->setPositiveAction(done);
    connect(header->negativeAction(), SIGNAL(triggered()), this, SLOT(dismiss()));
    connect(header->positiveAction(), SIGNAL(triggered()), this, SLOT(acceptRegion()));
    setHeaderWidget(header);
}

void RegionView::onItemClicked(const QModelIndex &index)
{
    if (!(index == getCurrentRegionIdx())) {
        setDoneButtonEnabled(true);
    }
}

void RegionView::initListView()
{
    scrollToSelected();
    selectCurrentRegion();
    list->setFocus();
    setDoneButtonEnabled(false);
}

void RegionView::selectCurrentRegion()
{
    selectionPending = false;
    QModelIndex index = getCurrentRegionIdx();
    if (index.isValid()) {
        list->selectItem(index);
    }
}

void RegionView::scrollToSelected()
{
    QModelIndex index = getCurrentRegionIdx();
    if (index.isValid()) {
        list->scrollTo(index, MList::PositionAtCenterHint);
    }
}

QModelIndex RegionView::getCurrentRegionIdx()
{
    QString region = BusinessLogic::instance()->getRegion();
    QModelIndex index = RegionModel::instance()->getIndex(region);
    return translateModelIndex(index);
}

void RegionContentHeaderCreator::updateCell(const QModelIndex &index, MWidget *cell) const
{
    if (cell && index.isValid()) {
        RegionHeaderCell *headerCell = qobject_cast<RegionHeaderCell *>(cell);
        if (headerCell) {
            QVariant data = index.data();
            QStringList row = data.toStringList();
            headerCell->setTitle(row[0]);
        }
    }
}

void RegionView::acceptRegion()
{
    QModelIndexList selected = list->selectionModel()->selectedIndexes();
    if (selected.count() > 0) {
        QModelIndex index = selected[0];
        itemAcceptedSlot(index);
    }
    dismiss();
}

void RegionView::itemAcceptedSlot(const QModelIndex &index)
{
    QStringList row = index.data().toStringList();
    if (row.count() == 2) {
        regionAccepted = true;
        RegionModel::instance()->disableRetranslate(true);
        BusinessLogic::instance()->setRegion(row[1]);
    }
}

QModelIndex RegionView::translateModelIndex(const QModelIndex &index)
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

void RegionView::setDoneButtonEnabled(bool enabled)
{
    MBasicSheetHeader *header = qobject_cast<MBasicSheetHeader *>(headerWidget());
    if (header) {
        QAction *done = header->positiveAction();
        if (done) {
            done->setEnabled(enabled);
        }
    }
}

void RegionView::callSelectCurrentRegion()
{
    if (!selectionPending) {
        QTimer::singleShot(0, this, SLOT(selectCurrentRegion()));
        selectionPending = true;
    }
}

void RegionView::displayEnteredSlot()
{
    if (!listInitialized) {
        QTimer::singleShot(0, this, SLOT(initListView()));
        listInitialized = true;
    }
}

QGraphicsLinearLayout *RegionView::getLayout()
{
    MPannableViewport *viewport = dynamic_cast<MPannableViewport *>(centralWidget());
    if (viewport) {
        return dynamic_cast<QGraphicsLinearLayout *>(viewport->widget()->layout());
    }
    return 0;
}
