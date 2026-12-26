#ifndef DATACOUNTERVALUE_H
#define DATACOUNTERVALUE_H

#include <QString>
#include <QVariant>

// Number of bytes. The user sees and writes it in megabytes.
class DataCounterValue    // sizeof 0x8
{
public:
    DataCounterValue() : m_bytes(0) {}
    DataCounterValue(const QVariant &value) : m_bytes(value.isNull() ? 0 : value.toULongLong()) {}
    DataCounterValue(const DataCounterValue &other) : m_bytes(other.m_bytes) {}
    DataCounterValue(const QString &value, bool isBytes);

    void fromUiMegas(const QString &megas);
    QString toUiMegas() const;

    DataCounterValue &operator=(const QVariant &value);
    DataCounterValue &operator=(const unsigned long long &bytes);
    DataCounterValue &operator=(const DataCounterValue &other);

    operator unsigned long long() const { return m_bytes; }
    void clear() { m_bytes = 0; }
    QVariant toVariant() const { return QString::number(m_bytes); }

private:
    unsigned long long m_bytes;    // 0x0
};

#endif
