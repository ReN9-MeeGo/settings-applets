#include "datacountervalue.h"

#include <MLocale>
#include <QRegExp>

DataCounterValue::DataCounterValue(const QString &value, bool isBytes)
{
    if (isBytes)
        m_bytes = value.toLongLong() < 0 ? 0 : value.toULongLong();
    else
        fromUiMegas(value);
}

void DataCounterValue::fromUiMegas(const QString &megas)
{
    QString text = megas.trimmed();
    QRegExp decimalPoint("[\\.|\\,|\\" + MLocale().decimalPoint() + "]");
    int index = text.indexOf(decimalPoint);
    if (index < 0) {
        m_bytes = text.toLongLong() < 0 ? 0 : text.toULongLong() * 1000000;
    } else {
        double tenths = text.replace(index, 1, '.').toDouble() * 10;
        m_bytes = tenths < 0 ? 0 : (unsigned long long)(tenths + 0.5) * 100000;
    }
}

QString DataCounterValue::toUiMegas() const
{
    return QString().sprintf("%.1f", (m_bytes / 1000) * 0.001);
}

DataCounterValue &DataCounterValue::operator=(const QVariant &value)
{
    if (value.isNull() || value.toLongLong() < 0)
        m_bytes = 0;
    else
        m_bytes = value.toULongLong();
    return *this;
}

DataCounterValue &DataCounterValue::operator=(const unsigned long long &bytes)
{
    m_bytes = bytes;
    return *this;
}

DataCounterValue &DataCounterValue::operator=(const DataCounterValue &other)
{
    if (this != &other)
        m_bytes = other.m_bytes;
    return *this;
}
