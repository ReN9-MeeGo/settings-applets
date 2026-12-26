#include "dataamountwidget.h"

#include <MLocale>
#include "datacounters.h"

DataAmountWidget::DataAmountWidget(DataAmountWidget::DataAmountWidgetType type, QGraphicsItem *parent) :
    SettingsItem(TitleWithSubtitle, parent),
    m_type(type)
{
    setObjectName(QString("DataAmount_%1").arg(type));
    MLocale locale;
    locale.installTrCatalog("libdatacounterdialog");
    MLocale::setDefault(locale);
    retranslateUi();
}

DataAmountWidget::~DataAmountWidget()
{
}

void DataAmountWidget::retranslateUi()
{
    if (m_type == Sent)
        setTitle(qtTrId(DataCounters::SentText));
    else
        setTitle(qtTrId(DataCounters::ReceivedText));
    setSubtitle(qtTrId(DataCounters::MBText).arg(MLocale().formatNumber(m_amount.toDouble())));
}

void DataAmountWidget::setDataAmount(const QString &megas)
{
    m_amount = megas;
    retranslateUi();
}
