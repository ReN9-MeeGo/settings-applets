#include "displaywidget.h"
#include "dcpdisplaylangconf.h"
#include "languagemodel.h"
#include "message.h"
#include <MApplication>
#include <MBanner>
#include <MBasicSheetHeader>
#include <MInputMethodState>
#include <MLabel>
#include <mlabelstyle.h>
#include <MList>
#include <MListFilter>
#include <MMessageBox>
#include <MModalSceneWindow>
#include <MPannableViewport>
#include <MProgressIndicator>
#include <MSortFilterProxyModel>
#include <MTextEdit>
#include <MTheme>
#include <MWidgetCreator>
#include <QAction>
#include <QDebug>
#include <QGraphicsGridLayout>
#include <QGraphicsLinearLayout>
#include <QItemSelectionModel>
#include <QTimer>

M_REGISTER_WIDGET_NO_CREATE(DisplayWidget)

QString langId(const QModelIndex &index)
{
    QStringList data = index.data(LanguageModel::DataRole).toStringList();
    if (data.count() > 0) {
        return data.at(0);
    }
    return QString();
}

DisplayLangCellCreator::DisplayLangCellCreator()
{
    const MLabelStyle *style =
        qobject_cast<const MLabelStyle *>(MTheme::style("MLabelStyle", "CommonSingleTitleAccented"));
    if (style) {
        highlightStyle = "<style> hi { color: " + style->color().name()
                         + "; font-weight: bold; text-decoration: underline; } </style>";
    }
}

QString DisplayLangCellCreator::formatText(QString text) const
{
    if (highlightText.isEmpty()) {
        return text;
    }
    QString result = text;
    int position = result.indexOf(highlightText, 0, Qt::CaseInsensitive);
    if (position != -1) {
        result.insert(position + highlightText.length(), QString("</hi>"));
        result.insert(position, QString("<hi>"));
    }
    return highlightStyle + result;
}

void DisplayLangCellCreator::updateCell(const QModelIndex &index, MWidget *cell) const
{
    if (!cell) {
        return;
    }
    if (!index.isValid()) {
        return;
    }
    DisplayLangItem *item = qobject_cast<DisplayLangItem *>(cell);
    if (item) {
        QStringList data = index.data(LanguageModel::DataRole).toStringList();
        item->setTitle(formatText(data[1]));
    }
}

DisplayWidget::DisplayWidget() :
    dialog(0),
    spinner(0),
    selectable(true),
    titleLabel(0)
{
    DCP_FUNC_START
    initWidget();
    DCP_FUNC_END
}

DisplayWidget::~DisplayWidget()
{
    DCP_FUNC_START
    delete dialog;
    DCP_FUNC_END
}

void DisplayWidget::initWidget()
{
    QGraphicsLinearLayout *layout = new QGraphicsLinearLayout(Qt::Vertical);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    QGraphicsWidget *container = new QGraphicsWidget;
    container->setLayout(layout);
    MPannableViewport *viewport = new MPannableViewport;
    viewport->setObjectName("pannableViewport");
    setStyleName("Inverted");

    titleLabel = new MLabel(qtTrId("qtn_comm_settings_language"));
    titleLabel->setStyleName("CommonHeaderInverted");
    layout->addItem(titleLabel);

    list = new MList;
    list->setObjectName("DisplayWidgetMList");
    list->setStyleName("CommonListInverted");
    cellCreator = new DisplayLangCellCreator;
    list->setCellCreator(cellCreator);
    list->setSelectionMode(MList::SingleSelection);
    LanguageModel *model = LanguageModel::instance();
    model->setGrouped(true);
    list->setItemModel(model);
    list->setShowGroups(true);
    list->setIndexVisible(true);

    MListFilter *filter = list->filtering();
    filter->setEnabled(true);
    filter->setFilterMode(MListFilter::FilterAsSubstring);
    filter->setFilterRole(LanguageModel::NameRole);
    filter->editor()->setVisible(false);
    connect(filter, SIGNAL(listPannedUpFromTop()), this, SLOT(filteringVKBSlot()));
    connect(filter->editor(), SIGNAL(textChanged()), this, SLOT(liveFilteringTextChangedSlot()));

    retranslateUiWidgets();
    connect(this, SIGNAL(displayEntered()), this, SLOT(displayEnteredSlot()));

    if (model->groupCount() == 0) {
        MLabel *label = new MLabel("No language installed", this);
        label->setStyleName("CommonSingleTitleInverted");
        layout->addItem(label);
    } else {
        layout->addItem(list);
    }
    viewport->setWidget(container);
    setCentralWidget(viewport);
    addHeader();
    selectCurrentLanguage();
    connect(list, SIGNAL(itemClicked (QModelIndex)), this, SLOT(onItemClicked (QModelIndex)));
    connect(list->filtering()->editor(), SIGNAL(returnPressed()), this, SLOT(hideVKB()));
}

void DisplayWidget::hideVKB()
{
    MInputMethodState::closeSoftwareInputPanel();
    list->setFocus();
    hideEmptyTextEdit();
}

void DisplayWidget::polishEvent()
{
}

void DisplayWidget::onLanguageSelected()
{
    if (!selectable) {
        qDebug() << "selected during transition";
    } else if (selectedLanguage.isEmpty()) {
        qWarning("Selected index is invalid");
    } else {
            QString current = langId(currentLanguageProxyIndex());
        if (selectedLanguage == current) {
            dismiss();
            return;
        }
            selectable = false;
            if (SystemControl::needToRebootAfterLanguageChange()) {
                changeLanguageDialog()->appear();
            } else {
                onChangeLanguageDialogAccepted();
            }
    }
}

void DisplayWidget::onItemClicked(const QModelIndex &index)
{
    QString language = langId(index);
    if (!(selectedLanguage == language)) {
        selectedLanguage = language;
        setDoneButtonEnabled(true);
    }
}

MMessageBox *DisplayWidget::changeLanguageDialog()
{
    if (!dialog) {
        dialog = new MMessageBox(qtTrId("qtn_lang_change_title"), qtTrId("qtn_lang_change_query"),
                                 M::YesButton | M::NoButton);
        connect(dialog, SIGNAL(accepted()), this, SLOT(onChangeLanguageDialogAccepted()));
        connect(dialog, SIGNAL(rejected()), this, SLOT(onChangeLanguageDialogRejected()));
    }
    return dialog;
}

void DisplayWidget::onChangeLanguageDialogAccepted()
{
    if (SystemControl::needToRebootAfterLanguageChange()) {
        if (systemControl.isUsbConnected()) {
            MBanner *banner = new MBanner;
            banner->setStyleName("InformationBanner");
            banner->setTitle(qtTrId("qtn_lang_usb_reboot_fail"));
            banner->appear(MApplication::activeWindow(), MSceneWindow::DestroyWhenDone);
            selectable = true;
            return;
        }
        showFullScreenMessage(qtTrId("qtn_lang_change_down"), qtTrId("qtn_lang_wait"));
    } else {
        startSpinner();
    }
    QTimer::singleShot(1000, this, SLOT(changeLanguageAndClose()));
}

void DisplayWidget::onChangeLanguageDialogRejected()
{
    selectable = true;
    dismiss();
}

void DisplayWidget::changeLanguageAndClose()
{
    DcpDisplayLangConf::instance()->setDisplayLanguage(selectedLanguage);
    if (SystemControl::needToRebootAfterLanguageChange()) {
        QTimer::singleShot(1000, &systemControl, SLOT(reboot()));
        return;
    }
    if (spinner) {
        spinner->disappear();
        spinner = 0;
    } else {
        qCritical() << "spinner is already destroyed";
    }
    dismiss();
    selectable = true;
}

void DisplayWidget::startSpinner()
{
    if (spinner) {
        qCritical() << "spinner is already shown";
        return;
    }
    spinner = new MModalSceneWindow;
    spinner->setStyleName("SpinnerWindow");
    MProgressIndicator *indicator = new MProgressIndicator(spinner, MProgressIndicator::spinnerType);
    indicator->setUnknownDuration(true);
    indicator->setStyleName("CommonLargeSpinnerInverted");
    QGraphicsGridLayout *layout = new QGraphicsGridLayout;
    // Equal arms: only this form gives the original register choice
    if (spinner)
        spinner->setLayout(layout);
    else
        spinner->setLayout(layout);
    layout->addItem(indicator, 1, 1);
    layout->setRowStretchFactor(0, 1);
    layout->setRowStretchFactor(2, 1);
    layout->setColumnStretchFactor(0, 1);
    layout->setColumnStretchFactor(2, 1);
    spinner->appear(MApplication::activeWindow(), MSceneWindow::DestroyWhenDone);
}

QString DisplayWidget::title() const
{
    return qtTrId("qtn_comm_settings_language");
}

void DisplayWidget::retranslateUi()
{
    retranslateUiWidgets();
    LanguageModel::instance()->retranslateModel();
    selectCurrentLanguage();
}

void DisplayWidget::retranslateUiWidgets()
{
    if (titleLabel) {
        titleLabel->setText(qtTrId("qtn_comm_settings_language"));
    }
    MBasicSheetHeader *header = qobject_cast<MBasicSheetHeader *>(headerWidget());
    if (header) {
        header->positiveAction()->setText(qtTrId("qtn_comm_command_done"));
        header->negativeAction()->setText(qtTrId("qtn_comm_cancel"));
    }
}

void DisplayWidget::changeOrientation(M::Orientation)
{
}

void DisplayWidget::selectCurrentLanguage()
{
    list->filtering()->editor()->clear();
    selectItem(currentLanguageProxyIndex());
    scrollToSelected();
    list->setFocus();
}

void DisplayWidget::selectItem(const QModelIndex &index)
{
    selectedLanguage = langId(index);
    list->selectItem(index);
}

void DisplayWidget::scrollToSelected()
{
    QItemSelectionModel *selection = list->selectionModel();
    if (selection) {
        QModelIndexList indexes = selection->selection().indexes();
#ifdef NON_MATCHING
        if (indexes.isEmpty())
            return;
#endif
        QModelIndex index = translateModelIndex(indexes[0]);
        if (index.isValid()) {
            list->scrollTo(index, MList::PositionAtTopHint);
            list->setFocus();
        } else {
            qWarning("selected index is not valid!");
        }
        list->setIndexDisplayMode(MList::Floating);
    }
}

void DisplayWidget::liveFilteringTextChangedSlot()
{
    if (list->filtering()->editor()->text() == "" && list->filtering()->editor()->isOnDisplay()) {
        QTimer::singleShot(1500, this, SLOT(hideEmptyTextEdit()));
    } else if (list->filtering()->editor()->text() != "" && !list->filtering()->editor()->isOnDisplay()) {
        showTextEdit(true);
    }

    QString text = list->filtering()->editor()->text();
    cellCreator->setHighlightText(text);
    list->filtering()->proxy()->invalidate();

    if (!selectedLanguage.isEmpty()) {
        QModelIndex index = langIdProxyIdx(selectedLanguage);
        if (index.isValid()) {
            list->selectItem(index);
        }
    }
}

void DisplayWidget::hideEmptyTextEdit()
{
    if (list->filtering()->enabled() && list->filtering()->editor()->text() == "") {
        showTextEdit(false);
    }
}

void DisplayWidget::filteringVKBSlot()
{
    if (!list->filtering()->editor()->isOnDisplay()) {
        showTextEdit(true);
        list->filtering()->editor()->setFocus();
    }
}

void DisplayWidget::dismissEvent(MDismissEvent *)
{
    list->filtering()->editor()->clear();
    showTextEdit(false);
    setDoneButtonEnabled(false);
}

void DisplayWidget::showTextEdit(bool show)
{
    MTextEdit *editor = list->filtering()->editor();
    QGraphicsLinearLayout *layout = getLayout();
    if (!layout) {
        return;
    }
    if (show && !editor->isOnDisplay()) {
        qDebug() << "Textedit is visible";
        editor->setVisible(true);
        layout->insertItem(1, editor);
        list->setLayoutPosition(M::TopCenterPosition);
    } else if (editor->isOnDisplay()) {
        list->setFocus();
        qDebug() << "Textedit is NOT visible";
        editor->setVisible(false);
        layout->removeAt(1);
        editor->setText("");
    }
}

QModelIndex DisplayWidget::currentLanguageProxyIndex()
{
    return langIdProxyIdx(DcpDisplayLangConf::instance()->displayLanguage());
}

QModelIndex DisplayWidget::langIdProxyIdx(const QString &language)
{
    QString name = DcpDisplayLangConf::fullName(language);
    QModelIndex index = LanguageModel::instance()->getIndex(name);
    return translateModelIndex(index);
}

QModelIndex DisplayWidget::translateModelIndex(const QModelIndex &index)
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
        qWarning() << "original language model not found in proxy chain";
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

void DisplayWidget::addHeader()
{
    MBasicSheetHeader *header = new MBasicSheetHeader;
    header->setStyleName("Inverted");
    header->setNegativeAction(new QAction(qtTrId("qtn_comm_cancel"), header));
    QAction *done = new QAction(qtTrId("qtn_comm_command_done"), header);
    done->setEnabled(false);
    header->setPositiveAction(done);
    connect(header->negativeAction(), SIGNAL(triggered()), this, SLOT(cancelSheet()));
    connect(header->positiveAction(), SIGNAL(triggered()), this, SLOT(acceptLanguage()));
    setHeaderWidget(header);
}

void DisplayWidget::setDoneButtonEnabled(bool enabled)
{
    MBasicSheetHeader *header = qobject_cast<MBasicSheetHeader *>(headerWidget());
    if (header) {
        QAction *done = header->positiveAction();
        if (done) {
            done->setEnabled(enabled);
        }
    }
}

void DisplayWidget::cancelSheet()
{
    dismiss();
    selectCurrentLanguage();
}

void DisplayWidget::acceptLanguage()
{
    if (!selectedLanguage.isEmpty()) {
        onLanguageSelected();
    } else {
        dismiss();
    }
}

void DisplayWidget::showFullScreenMessage(const QString &label1, const QString &label2)
{
    MLabel *first = new MLabel(label1);
    first->setAlignment(Qt::AlignCenter);
    first->setStyleName("CommonTitleInverted");
    MLabel *second = new MLabel(label2);
    second->setAlignment(Qt::AlignCenter);
    second->setStyleName("CommonTitleInverted");

    QGraphicsLinearLayout *layout = new QGraphicsLinearLayout(Qt::Vertical);
    layout->addStretch();
    layout->addItem(first);
    layout->addItem(second);
    layout->addStretch();

    MModalSceneWindow *window = new MModalSceneWindow;
    window->setStyleName("LanguageFullScreenMessage");
    window->setLayout(layout);
    window->appear(MApplication::activeWindow(), MSceneWindow::DestroyWhenDone);
}

QGraphicsLinearLayout *DisplayWidget::getLayout()
{
    MPannableViewport *viewport = dynamic_cast<MPannableViewport *>(centralWidget());
    if (viewport) {
        return dynamic_cast<QGraphicsLinearLayout *>(viewport->widget()->layout());
    }
    return 0;
}

void DisplayWidget::displayEnteredSlot()
{
    list->setFocus();
}
