#ifndef STRINGIE_H
#define STRINGIE_H

#include <QString>

//! Texts for sizes in bytes.
class Stringie
{
public:
    static QString usage(quint64 used, quint64 total);
    static QString totals(quint64 total);
    static QString sizeString(quint64 size);

private:
    static void generate_labels();

    static QString unit_labels[3];
    static QString outof;
    static bool labels_generated;
};

#endif
