#include "datacounterwidget.h"

#include <MLabel>
#include <MLayout>
#include <MLinearLayoutPolicy>
#include <MLocale>
#include <QDateTime>
#include <QStringList>
#include <QTimer>
#include "calltimerscontainer.h"
#include "countercontainer.h"
#include "datacounters.h"
#include "debug.h"
#include "storageif.h"

static const int InitTimeout = 1500;

static inline MLabel *createLabel(QGraphicsItem *parent, const QString &name)
{
    MLabel *label = new MLabel(parent);
    label->setStyleName("CommonHeaderInverted");
    label->setObjectName(name);
    label->setSizePolicy(label->sizePolicy().horizontalPolicy(), QSizePolicy::Fixed);
    return label;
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
    spacer->setStyleName("CommonSmallSpacer");
    return spacer;
}

static inline QList<StorageKeys::KeyId> storageKeys()
{
    return QList<StorageKeys::KeyId>()
        << StorageKeys::HomeTxBytes << StorageKeys::HomeRxBytes << StorageKeys::HomePeriod
        << StorageKeys::HomeLastReset << StorageKeys::HomePeriodUi
        << StorageKeys::RoamingTxBytes << StorageKeys::RoamingRxBytes << StorageKeys::RoamingPeriod
        << StorageKeys::RoamingPeriodUi << StorageKeys::RoamingLastReset;
}

void DataCounterWidget::resetDataAmounts()
{
    TRACE;
    CounterContainer *container = qobject_cast<CounterContainer *>(sender());
#ifdef NON_MATCHING
    if (!container)
        return;
#endif
    if (container) {
        QString date = currentGenericDate();
        storage()->setValue(container->resetKey(), date);
        storage()->setValue(container->receivedKey(), "0");
        storage()->setValue(container->sentKey(), "0");
        DataCounterValue value;
        container->setSentDataAmount(value);
        container->setReceivedDataAmount(value);
        container->setResetDate(localDateString(date));
    }
}

DataCounterWidget::~DataCounterWidget()
{
    TRACE;
}

DataCounterWidget::DataCounterWidget(bool showTitle, QGraphicsWidget *parent) :
    DcpWidget(parent),
    m_callTimers(0),
    m_storage(0),
    m_title(0)
{
    TRACE;
    MLocale locale;
    locale.installTrCatalog("cellular-adaptation");
    MLocale::setDefault(locale);
    MLayout *layout = createLayout(this);
    m_policy = new MLinearLayoutPolicy(layout, Qt::Vertical);
    m_policy->setSpacing(0);
    if (showTitle) {
        m_title = createLabel(this, "headerLabel");
        m_title->setText(qtTrId(DataCounters::DataCounters));
        m_policy->addItem(m_title);
    }
    connect(this, SIGNAL(displayEntered()), this, SLOT(initWidget()));
    TRACE << "backup timer because signal displayEntered() has had random problems:" << InitTimeout << "ms";
    QTimer::singleShot(InitTimeout, this, SLOT(initWidget()));
    TRACE << "-out-";
}

void DataCounterWidget::initContainer(CounterContainer *container)
{
    TRACE;
    DataCounterValue value(storage()->value(container->sentKey(), 0));
    container->setSentDataAmount(value);
    value = storage()->value(container->receivedKey(), 0);
    container->setReceivedDataAmount(value);
    QVariant date = storage()->value(container->resetKey(), 0);
    container->setResetDate(localDateString(date.toString()));
    value.clear();
    if (container->widgetType() == CounterContainer::Roaming)
        value = container->defaultPeriod();
    DataCounterValue period(storage()->value(container->limitKey(), value.toVariant()));
    updateWarningPeriodUi(container, &period);
    connect(container, SIGNAL(resetAccepted()), this, SLOT(resetDataAmounts()));
    connect(container, SIGNAL(warningPeriodChanged(const QString)), this, SLOT(warningPeriodChanged(const QString)));
    connect(container, SIGNAL(warningSwitchToggled(bool)), this, SLOT(warningSwitchToggled(bool)));
    connect(this, SIGNAL(checkValidity()), container, SLOT(checkValidity()));
}

QString DataCounterWidget::localDateString(const QString &date)
{
    TRACE << date;
    if (date == QString(DataCounters::DefaultResetDate))
        return qtTrId(DataCounters::DefaultResetDate);
    QDateTime dateTime;
    QStringList parts = date.split(".");
    if (parts.count() < 3)
        dateTime = QDateTime::currentDateTime();
    else
        dateTime.setDate(QDate(parts.at(2).toInt(), parts.at(1).toInt(), parts.at(0).toInt()));
    return MLocale().formatDateTime(dateTime, MLocale::DateMedium, MLocale::TimeNone);
}

QString DataCounterWidget::currentGenericDate()
{
    TRACE;
    QDate date = QDateTime::currentDateTime().date();
    return QString("%1.%2.%3.%4").arg(date.day()).arg(date.month()).arg(date.year())
        .arg(QDateTime::currentDateTime().toTime_t());
}

StorageIf *DataCounterWidget::storage()
{
    if (!m_storage) {
        m_storage = new StorageIf(storageKeys(), this);
        connect(m_storage, SIGNAL(valueChanged(int, QVariant)), this, SLOT(valueChanged(int, QVariant)));
    }
    return m_storage;
}

void DataCounterWidget::warningSwitchToggled(bool state)
{
    TRACE;
    CounterContainer *container = qobject_cast<CounterContainer *>(sender());
#ifdef NON_MATCHING
    if (!container)
        return;
#endif
    storage()->blockSignals(true);
    if (state) {
        DataCounterValue period(storage()->value(container->periodKey(), 0));
        storage()->setValue(container->limitKey(), period.toVariant());
    } else {
        storage()->setValue(container->limitKey(), "0");
    }
    storage()->blockSignals(false);
}

bool DataCounterWidget::back()
{
    emit checkValidity();
    return DcpWidget::back();
}

void DataCounterWidget::initWidget()
{
    disconnect(this, SIGNAL(displayEntered()), this, SLOT(initWidget()));
    TRACE;
    if (m_containers.count() > 0) {
        TRACE << "Initted already";
        return;
    }
    m_containers.insert(CounterContainer::Home, new CounterContainer(CounterContainer::Home,
        StorageKeys::HomeTxBytes, StorageKeys::HomeRxBytes, StorageKeys::HomePeriod,
        StorageKeys::HomePeriodUi, StorageKeys::HomeLastReset, this));
    m_containers.insert(CounterContainer::Roaming, new CounterContainer(CounterContainer::Roaming,
        StorageKeys::RoamingTxBytes, StorageKeys::RoamingRxBytes, StorageKeys::RoamingPeriod,
        StorageKeys::RoamingPeriodUi, StorageKeys::RoamingLastReset, this));
    m_callTimers = new CallTimersContainer(this);
    m_policy->addItem(m_callTimers);
    QHashIterator<int, CounterContainer *> it(m_containers);
    while (it.hasNext()) {
        it.next();
        storage()->blockSignals(true);
        initContainer(it.value());
        storage()->blockSignals(false);
        m_policy->addItem(it.value());
    }
    m_policy->addItem(createSpacer(this));
    retranslateUi();
}

void DataCounterWidget::updateWarningPeriodUi(CounterContainer *container, const DataCounterValue *limit)
{
    if (!limit)
        return;
    TRACE << limit->toUiMegas() << "MB";
    DataCounterValue previous(storage()->value(container->periodKey(), container->defaultPeriod().toVariant()));
    DataCounterValue period(previous);
    bool on = false;
    if (*limit != 0) {
        period = *limit;
        TRACE << "limit" << period.toUiMegas() << "MB";
        on = true;
    }
    if (previous != period)
        storage()->setValue(container->periodKey(), period.toVariant());
    TRACE << "set value" << period.toUiMegas() << "MB";
    container->setWarningPeriod(period.toUiMegas());
    container->setWarningSwitch(on);
}

void DataCounterWidget::warningPeriodChanged(const QString &period)
{
    TRACE << period;
    CounterContainer *container = qobject_cast<CounterContainer *>(sender());
#ifdef NON_MATCHING
    if (!container)
        return;
#endif
    DataCounterValue value(period, false);
    storage()->blockSignals(true);
    if (value != 0) {
        storage()->setValue(container->periodKey(), value.toVariant());
        if (storage()->value(container->limitKey(), 0).toULongLong() != 0) {
            TRACE << "set limit" << value.toUiMegas() << "MB";
            storage()->setValue(container->limitKey(), value.toVariant());
        }
    }
    storage()->blockSignals(false);
}

void DataCounterWidget::valueChanged(int key, QVariant value)
{
    TRACE << key << value;
    QHashIterator<int, CounterContainer *> it(m_containers);
    while (it.hasNext()) {
        it.next();
        CounterContainer *container = it.value();
        DataCounterValue amount(value);
        if (container->hasKey(key)) {
            if (key == StorageKeys::HomeTxBytes || key == StorageKeys::RoamingTxBytes) {
                container->setSentDataAmount(amount);
            } else if (key == StorageKeys::HomeRxBytes || key == StorageKeys::RoamingRxBytes) {
                container->setReceivedDataAmount(amount);
            } else if (key == StorageKeys::HomePeriod || key == StorageKeys::RoamingPeriod) {
                updateWarningPeriodUi(container, &amount);
            } else if (key == StorageKeys::HomeLastReset || key == StorageKeys::RoamingLastReset) {
                container->setResetDate(localDateString(value.toString()));
            }
            return;
        }
    }
}

void DataCounterWidget::retranslateUi()
{
    TRACE;
    if (m_title)
        m_title->setText(qtTrId(DataCounters::DataCounters));
    QHashIterator<int, CounterContainer *> it(m_containers);
    while (it.hasNext()) {
        it.next();
        QVariant date = storage()->value(it.value()->resetKey(), QString(DataCounters::DefaultResetDate));
        QString local = localDateString(date.toString());
        it.value()->setResetDate(local);
    }
}
