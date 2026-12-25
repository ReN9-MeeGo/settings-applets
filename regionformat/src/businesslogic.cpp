#include "businesslogic.h"
#include <MLocale>
#include <QDateTime>
#include <QVariant>

static const QString latinLocale("en");
static const QString arabicLocale("ar");
static const QString defaultRegion("en_GB");
static const QString regionKey("/meegotouch/i18n/region");
static const QString userRegionKey("/meegotouch/i18n/userselectedregion");
static const QString userNumberKey("/meegotouch/i18n/userselectednumberformat");
static const QString lcTimeKey("/meegotouch/i18n/lc_time");
static const QString lcCollateKey("/meegotouch/i18n/lc_collate");
static const QString lcNumericKey("/meegotouch/i18n/lc_numeric");
static const QString lcMonetaryKey("/meegotouch/i18n/lc_monetary");

BusinessLogic *BusinessLogic::instance()
{
    static BusinessLogic logic;
    return &logic;
}

BusinessLogic::BusinessLogic() :
    regionItem(regionKey),
    userRegionItem(userRegionKey),
    userNumberItem(userNumberKey),
    lcTimeItem(lcTimeKey),
    lcCollateItem(lcCollateKey),
    lcNumericItem(lcNumericKey),
    lcMonetaryItem(lcMonetaryKey)
{
    if (getRegion().isEmpty()) {
        setRegion(defaultRegion);
    }

    locale = new MLocale;
    locale->connectSettings();
    connect(locale, SIGNAL(settingsChanged()), this, SLOT(settingsChangedSlot()));

    connect(&settingsTimer, SIGNAL(timeout()), this, SLOT(timeoutSlot()));
    settingsTimer.setInterval(100);
    settingsTimer.setSingleShot(true);

    connect(&regionItem, SIGNAL(valueChanged()), this, SLOT(regionChangedSlot()));
}

BusinessLogic::~BusinessLogic()
{
    locale->disconnectSettings();
    delete locale;
}

void BusinessLogic::timeoutSlot()
{
    emit settingsChanged();
}

void BusinessLogic::settingsChangedSlot()
{
    settingsTimer.start();
}

void BusinessLogic::regionChangedSlot()
{
    emit regionChanged();
}

void BusinessLogic::setRegion(const QString &region)
{
    regionItem.set(region);
    userRegionItem.set(true);
    setLcTime(region);
    setLcCollate(region);
    setLcNumeric(region);
    setLcMonetary(region);
}

void BusinessLogic::setNumberFormat(BusinessLogic::NumberFormat format)
{
    switch (format) {
    case Latin:
        setLcNumeric(latinLocale);
        userNumberItem.set(true);
        break;
    case Arabic:
        setLcNumeric(arabicLocale);
        userNumberItem.unset();
        break;
    default:
        break;
    }
}

void BusinessLogic::setLcTime(const QString &locale)
{
    lcTimeItem.set(locale);
}

void BusinessLogic::setLcCollate(const QString &locale)
{
    lcCollateItem.set(locale);
}

void BusinessLogic::setLcNumeric(const QString &locale)
{
    userNumberItem.unset();
    QString value = locale;
    lcNumericItem.set(value);
}

void BusinessLogic::setLcMonetary(const QString &locale)
{
    lcMonetaryItem.set(locale);
}

QString BusinessLogic::getRegion() const
{
    QString region = regionItem.value().toString();
    return region;
}

QString BusinessLogic::getLcTime() const
{
    return lcTimeItem.value().toString();
}

QString BusinessLogic::getLcCollate() const
{
    return lcCollateItem.value().toString();
}

QString BusinessLogic::getLcNumeric() const
{
    return lcNumericItem.value().toString();
}

QString BusinessLogic::getLcMonetary() const
{
    return lcMonetaryItem.value().toString();
}

QStringList BusinessLogic::getNumberFormatEndonymList() const
{
    MLocale latin(latinLocale);
    MLocale arabic(arabicLocale);
    QStringList list;
    list << latin.formatNumber(12345) << arabic.formatNumber(12345);
    return list;
}

QString BusinessLogic::dateExample() const
{
    return locale->formatDateTime(QDateTime::currentDateTime(), MLocale::DateFull, MLocale::TimeNone);
}

QString BusinessLogic::timeExample() const
{
    QString text = locale->formatDateTime(QDateTime::currentDateTime(), MLocale::DateNone, MLocale::TimeShort);
    text += "; ";
    text += locale->formatDateTime(QDateTime::currentDateTime().addSecs(12 * 60 * 60), MLocale::DateNone,
                                   MLocale::TimeShort);
    return text;
}

QString BusinessLogic::numberExample(double number) const
{
    return locale->formatNumber(number, 2);
}

QString BusinessLogic::currencyExample(double amount) const
{
    return locale->formatCurrency(amount, "");
}
