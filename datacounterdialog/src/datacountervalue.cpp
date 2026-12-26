#include "datacountervalue.h"

#include <MLocale>
#include <QRegExp>

DataCounterValue::DataCounterValue(const QString &value, bool isBytes)
{
    if (!isBytes)
        fromUiMegas(value);
    else
        m_bytes = value.toLongLong() < 0 ? 0 : value.toULongLong();
}

void DataCounterValue::fromUiMegas(const QString &megas)
{
    QString text = megas.trimmed();
    QRegExp decimalPoint("[\\.|\\,|\\" + MLocale().decimalPoint() + "]", Qt::CaseInsensitive);
    int index = text.indexOf(decimalPoint);
    if (index >= 0) {
        double tenths = text.replace(index, 1, '.').toDouble() * 10;
        m_bytes = tenths < 0 ? 0 : (unsigned long long)(tenths + 0.5) * 100000;
    } else {
        m_bytes = text.toULongLong() * 1000000 * (text.toLongLong() >= 0);
    }
}

QString DataCounterValue::toUiMegas() const
{
    unsigned long long bytes = m_bytes;
    return QString().sprintf("%.1f", (bytes / 1000) * 0.001);
}

DataCounterValue &DataCounterValue::operator=(const QVariant &value)
{
    m_bytes = value.isNull() || value.toLongLong() < 0 ? 0 : value.toULongLong();
    return *this;
}

DataCounterValue &DataCounterValue::operator=(const DataCounterValue &other)
{
    if (this != &other)
        m_bytes = other.m_bytes;
    return *this;
}

DataCounterValue &DataCounterValue::operator=(const unsigned long long &bytes)
{
    m_bytes = bytes;
    return *this;
}
