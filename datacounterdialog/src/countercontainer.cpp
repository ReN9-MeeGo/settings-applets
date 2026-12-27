#include "countercontainer.h"

#include <MButton>
#include <MHelpButton>
#include <MInputMethodState>
#include <MLabel>
#include <MLayout>
#include <MLinearLayoutPolicy>
#include <MLocale>
#include <MMessageBox>
#include <MTextEdit>
#include <QRegExpValidator>
#include "dataamountwidget.h"
#include "datacounters.h"
#include "debug.h"
#include "settingsitem.h"

static inline MWidgetController *createBackground(QGraphicsItem *parent, const QString &style)
{
    MWidgetController *panel = new MWidgetController(parent);
    panel->setViewType("background");
    panel->setStyleName(style);
    return panel;
}

static inline MWidgetController *createPanel(QGraphicsItem *parent)
{
    return createBackground(parent, "CommonLargePanelInverted");
}

static inline MLayout *createLayout(QGraphicsLayoutItem *parent)
{
    MLayout *layout = new MLayout(parent);
    layout->setContentsMargins(0, 0, 0, 0);
    return layout;
}

static inline MLabel *createSpacer(QGraphicsItem *parent)
{
    MLabel *spacer = new MLabel(parent);
    spacer->setStyleName("CommonSpacer");
    return spacer;
}

CounterContainer::CounterContainer(CounterContainer::Type type, int sentKey, int receivedKey, int limitKey, int periodKey, int resetKey, QGraphicsItem *parent) :
    MContainer(parent),
    m_type(type),
    m_sent(0),
    m_received(0),
    m_resetButton(0),
    m_subTitle(0),
#ifdef NON_MATCHING
    m_resetItem(0),
    m_warningItem(0),
    m_periodEdit(0),
    m_periodLabel(0),
#endif
    m_sentKey(sentKey),
    m_receivedKey(receivedKey),
    m_limitKey(limitKey),
    m_periodKey(periodKey),
    m_resetKey(resetKey),
    m_toolbarId(-1)
{
    setStyleName("CommonContainerInverted");
    setObjectName(QString("CounterContainer_%1").arg(type));
    TRACE << "type of" << type;
    createContent();
    initLayout();
    retranslateUi();
}

CounterContainer::Type CounterContainer::widgetType()
{
    TRACE << m_type;
    return m_type;
}

MWidgetController *CounterContainer::counterWidget()
{
    MWidgetController *panel = createPanel(centralWidget());
    MLayout *layout = new MLayout(panel);
    layout->setContentsMargins(0, 0, 0, 0);
    MLinearLayoutPolicy *policy = new MLinearLayoutPolicy(layout, Qt::Vertical);
    policy->setSpacing(0);
    policy->addItem(m_sent);
    policy->addItem(m_received);
    return panel;
}

void CounterContainer::setWarningPeriod(const QString &period)
{
    TRACE << m_type << "->" << period;
    m_periodEdit->blockSignals(true);
    m_periodEdit->setText(MLocale().toLocalizedNumbers(period));
    m_periodEdit->blockSignals(false);
    handleText(false);
    if (!period.isEmpty())
        m_previousPeriod = period;
}

DataCounterValue CounterContainer::defaultPeriod()
{
    TRACE << m_type;
    return DataCounterValue(m_type == Roaming ? QString("10") : QString("1000"), false);
}

void CounterContainer::handleText(bool emitChange)
{
    bool ok;
    double megas = MLocale().toLatinNumbers(m_periodEdit->text()).toDouble(&ok);
    TRACE << ok << megas;
    if (!ok) {
        m_periodEdit->blockSignals(true);
        m_periodEdit->clear();
        m_periodEdit->blockSignals(false);
    } else if (emitChange) {
        emitWarningPeriodChanged();
    }
    bool enabled = !m_periodEdit->text().isEmpty();
    MInputMethodState::instance()->setExtendedAttribute(m_toolbarId, "/keys", "actionKey", "enabled", enabled);
}

MWidgetController *CounterContainer::resetWidget()
{
    MWidgetController *panel = createPanel(centralWidget());
    MLayout *layout = new MLayout(panel);
    layout->setContentsMargins(0, 0, 0, 0);
    MLinearLayoutPolicy *policy = new MLinearLayoutPolicy(layout, Qt::Horizontal);
    policy->addItem(m_resetItem, Qt::AlignLeft);
    policy->addItem(m_resetButton, Qt::AlignRight | Qt::AlignVCenter);
    return panel;
}

void CounterContainer::handleTextAndEmitChange()
{
    handleText(true);
}

void CounterContainer::setSentDataAmount(DataCounterValue &value)
{
    QString megas = value.toUiMegas();
    TRACE << m_type << "->" << megas << "MB";
    m_sent->setDataAmount(megas);
}

void CounterContainer::inputMethodAreaChanged(const QRect &rect)
{
    if (rect.size() == QSize(0, 0)) {
        if (checkValidity()) {
            emitWarningPeriodChanged();
            setWarningPeriod(m_periodEdit->text());
        }
        m_periodEdit->clearFocus();
    }
}

bool CounterContainer::hasKey(int key) const
{
    TRACE << key;
    return m_sentKey == key || m_receivedKey == key || m_limitKey == key || m_periodKey == key || m_resetKey == key;
}

CounterContainer::~CounterContainer()
{
    TRACE << m_type;
}

void CounterContainer::initLayout()
{
    TRACE;
    MLayout *layout = createLayout(0);
    MLinearLayoutPolicy *policy = new MLinearLayoutPolicy(layout, Qt::Vertical);
    policy->setContentsMargins(0, 0, 0, 0);
    policy->setSpacing(0);
    policy->addItem(m_subTitle);
    policy->addItem(m_warningItem);
    policy->addItem(limitWidget());
    policy->addItem(counterWidget());
    policy->addItem(resetWidget());
    m_warningItem->showButton();
    centralWidget()->setLayout(layout);
}

void CounterContainer::setReceivedDataAmount(DataCounterValue &value)
{
    QString megas = value.toUiMegas();
    TRACE << m_type << "->" << megas << "MB";
    m_received->setDataAmount(megas);
}

void CounterContainer::closeVKB()
{
    MInputMethodState::closeSoftwareInputPanel();
    m_periodEdit->clearFocus();
}

void CounterContainer::setResetDate(const QString &date)
{
    TRACE << m_type << "->" << date;
    m_resetItem->setSubtitle(date);
}

void CounterContainer::emitWarningPeriodChanged()
{
    TRACE << m_type << m_periodEdit->text() << "emit:" << MLocale().toLatinNumbers(m_periodEdit->text());
    emit warningPeriodChanged(MLocale().toLatinNumbers(m_periodEdit->text()));
}

MWidgetController *CounterContainer::limitWidget()
{
    MWidgetController *panel = createPanel(centralWidget());
    MLayout *layout = new MLayout(panel);
    layout->setContentsMargins(0, 0, 0, 0);
    MLinearLayoutPolicy *policy = new MLinearLayoutPolicy(layout, Qt::Vertical);
    policy->setSpacing(0);
    MLocale locale;
    QStringList scripts = locale.localeScripts();
    if (scripts[0] == "Arab" || scripts[0] == "Hebr")
        m_periodLabel->setAlignment(Qt::AlignRight);
    policy->addItem(m_periodLabel);
    policy->addItem(m_periodEdit);
    policy->addItem(createSpacer(centralWidget()));
    return panel;
}

void CounterContainer::setWarningSwitch(bool on)
{
    TRACE << on;
    MButton *button = m_warningItem->button();
    button->blockSignals(true);
    button->setChecked(on);
    button->blockSignals(false);
}

bool CounterContainer::checkValidity()
{
    bool ok;
    double megas = MLocale().toLatinNumbers(m_periodEdit->text()).toDouble(&ok);
    if (ok) {
        m_periodEdit->blockSignals(true);
        DataCounterValue value(MLocale().toLatinNumbers(m_periodEdit->text()), false);
        m_periodEdit->setText(MLocale().toLocalizedNumbers(value.toUiMegas()));
        m_periodEdit->blockSignals(false);
    }
    if (m_periodEdit->text().isEmpty() || megas < 0.1) {
        TRACE << m_type << "previousPeriod:" << m_previousPeriod;
        emit warningPeriodChanged(m_previousPeriod);
        setWarningPeriod(m_previousPeriod);
        return false;
    }
    return true;
}

void CounterContainer::createContent()
{
    m_sent = new DataAmountWidget(DataAmountWidget::Sent, centralWidget());
    m_received = new DataAmountWidget(DataAmountWidget::Received, centralWidget());
    m_resetButton = new MButton(centralWidget());
    m_resetButton->setStyleName("CommonListButtonInverted");
    m_resetButton->setObjectName(QString("resetButton_%1").arg(m_type));
    connect(m_resetButton, SIGNAL(clicked()), this, SLOT(openResetDialog()));
    m_resetItem = new SettingsItem(SettingsItem::TitleWithSubtitle, centralWidget());
    m_resetItem->setObjectName(QString("resetItem_%1").arg(m_type));
    m_subTitle = new MLabel(centralWidget());
    m_subTitle->setObjectName(QString("subTitle_%1").arg(m_type));
    m_subTitle->setStyleName("CommonGroupHeaderInverted");
    m_subTitle->setAlignment(Qt::AlignRight);
    m_warningItem = new SettingsItem(SettingsItem::SwitchWithTitle, centralWidget());
    m_warningItem->setObjectName(QString("warningItem_%1").arg(m_type));
    m_warningItem->infoButton()->setPageID("CTX_IDUG_MEEGO_DATA_COSTS.html");
    m_warningItem->infoButton()->setObjectName(QString("warningInfo_%1").arg(m_type));
    m_warningItem->button()->setObjectName(QString("warningSwitch_%1").arg(m_type));
    connect(m_warningItem->button(), SIGNAL(toggled(bool)), this, SIGNAL(warningSwitchToggled(bool)));
    m_periodLabel = new MLabel(centralWidget());
    m_periodLabel->setStyleName("CommonFieldLabelInverted");
    m_periodLabel->setObjectName(QString("warningPeriodLabel_%1").arg(m_type));
    m_periodEdit = new MTextEdit(MTextEditModel::SingleLine);
    m_periodEdit->setStyleName("CommonSingleInputFieldInverted");
    m_periodEdit->setObjectName(QString("warningPeriodIput_%1").arg(m_type));
    m_periodEdit->setContentType(M::NumberContentType);
    QString pattern("\\b(\\d{1,9}\\b([\\.|\\,|\\" + MLocale().decimalPoint() + "])\\b\\d{1}|\\d{1,9})\\b");
    QRegExp megas(pattern, Qt::CaseInsensitive);
    m_periodEdit->setValidator(new QRegExpValidator(megas, this));
    connect(m_periodEdit, SIGNAL(returnPressed()), this, SLOT(closeVKB()));
    connect(m_periodEdit, SIGNAL(textChanged()), this, SLOT(handleTextAndEmitChange()));
    connect(m_periodEdit, SIGNAL(gainedFocus(Qt::FocusReason)), this, SLOT(handleTextAndEmitChange()));
    connect(MInputMethodState::instance(), SIGNAL(inputMethodAreaChanged(QRect)), this, SLOT(inputMethodAreaChanged(QRect)));
    m_toolbarId = MInputMethodState::instance()->registerAttributeExtension();
    MInputMethodState::instance()->setExtendedAttribute(m_toolbarId, "/keys", "actionKey", "icon", "");
    MInputMethodState::instance()->setExtendedAttribute(m_toolbarId, "/keys", "actionKey", "label", qtTrId(DataCounters::Done));
    MInputMethodState::instance()->setExtendedAttribute(m_toolbarId, "/keys", "actionKey", "highlighted", true);
    m_periodEdit->attachToolbar(m_toolbarId);
}

void CounterContainer::retranslateUi()
{
    TRACE;
    setTitle(qtTrId(DataCounters::DataTitle));
    if (m_type == Home)
        m_subTitle->setText(qtTrId(DataCounters::HomeTitle));
    else
        m_subTitle->setText(qtTrId(DataCounters::RoamingTitle));
    m_resetButton->setText(qtTrId(DataCounters::ResetText));
    m_resetItem->setTitle(qtTrId(DataCounters::LastResetText));
    m_warningItem->setTitle(qtTrId(DataCounters::LimitWarningText));
    m_periodLabel->setText(qtTrId(DataCounters::LimitText));
    MInputMethodState::instance()->setExtendedAttribute(m_toolbarId, "/keys", "actionKey", "label", qtTrId(DataCounters::Done));
}

void CounterContainer::openResetDialog()
{
    MMessageBox *box = new MMessageBox(qtTrId(DataCounters::Reset), qtTrId(DataCounters::ResetConfirm), M::YesButton | M::NoButton);
    connect(box, SIGNAL(accepted()), this, SIGNAL(resetAccepted()));
    connect(this, SIGNAL(destroyed(QObject*)), box, SLOT(close()), Qt::QueuedConnection);
    box->appear(MSceneWindow::DestroyWhenDone);
}
