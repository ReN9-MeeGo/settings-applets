#ifndef DATACOUNTERVALUE_H
#define DATACOUNTERVALUE_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <QString>
#include <QVariant>

class DataCounterValue
{

public:
    DataCounterValue(const QString &, bool);

public:
    void fromUiMegas(const QString &);    // ?
    void toUiMegas() const;    // ?
    void operator=(const QVariant &);    // ?
    void operator=(const unsigned long long &);    // ?
    void operator=(const DataCounterValue &);    // ?

private:
    // members: see notes
};

#endif
