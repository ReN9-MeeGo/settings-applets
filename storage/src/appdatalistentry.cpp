#include "appdatalistentry.h"

bool AppDataList::Entry::sortLessThan(Entry *a, Entry *b)
{
    return a->m_size > b->m_size;
}

AppDataList::Entry::Entry(const QString &name, quint64 size, const QString &icon) :
    m_name(name),
    m_size(size),
    m_icon(icon)
{
}
