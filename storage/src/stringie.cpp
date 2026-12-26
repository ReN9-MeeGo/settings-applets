#include "stringie.h"
#include <QStringList>

QString Stringie::unit_labels[3];
QString Stringie::outof;
bool Stringie::labels_generated = false;

QString Stringie::usage(quint64 used, quint64 total)
{
    if (!labels_generated) {
        generate_labels();
    }
    QString text("%1 %2 %3");
    text = text.arg(sizeString(used)).arg(outof).arg(sizeString(total));
    return text;
}

QString Stringie::totals(quint64 total)
{
    if (!labels_generated) {
        generate_labels();
    }
    return unit_labels[2].arg(total / 1000000000.0f, 0, 'f', 2);
}

QString Stringie::sizeString(quint64 size)
{
    if (!labels_generated) {
        generate_labels();
    }

    uint unit = 0;
    for (quint64 rest = size / 1000000; rest; rest /= 1000) {
        unit++;
    }
    if (unit > 2) {
        unit = 2;
    }

    float divisor = 1000;
    for (uint i = 0; i < unit; i++) {
        divisor *= 1000;
    }
    return unit_labels[unit].arg(size / divisor, 0, 'f', 1);
}

// The translations hold variants of different length, separated by U+009C
void Stringie::generate_labels()
{
    unit_labels[0] = qtTrId("qtn_comm_kilobytes").split(QChar(0x9c)).first();
    unit_labels[1] = qtTrId("qtn_comm_megabytes").split(QChar(0x9c)).first();
    unit_labels[2] = qtTrId("qtn_comm_gigabytes").split(QChar(0x9c)).first();
    outof = qtTrId("qtn_memu_used_gb").split(QChar(0x9c)).first();
    labels_generated = true;
}
