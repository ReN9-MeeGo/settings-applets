#ifndef APPDATALISTENTRY_H
#define APPDATALISTENTRY_H

#include "appdatalist.h"
#include <QString>

//! One application in the list.
class AppDataList::Entry    // sizeof 0x18
{
public:
    Entry(const QString &name, quint64 size, const QString &icon);

    QString name() const { return m_name; }
    quint64 size() const { return m_size; }
    QString icon() const { return m_icon; }

    static bool sortLessThan(Entry *a, Entry *b);

private:
    QString m_name;     // 0x0
    quint64 m_size;     // 0x8
    QString m_icon;     // 0x10
};

#endif
