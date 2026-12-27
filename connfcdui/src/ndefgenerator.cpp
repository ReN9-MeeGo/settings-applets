#include "ndefgenerator.h"
#include <QDataStream>
#include <QMap>
#include <QStringList>

class NDEFGenerator::RecordPrivate
{
public:
    QString uri;            // 0x0
    QString mimeType;       // 0x4
    QByteArray mimeData;    // 0x8
};

QByteArray NDEFGeneratorPrivate::generateUriRecord(const QString &uri, bool first, bool last,
                                                   const QByteArray &id) const
{
    // Abbreviation codes of the NFC Forum URI record type.
    static QMap<QString, unsigned char> prefixes;
    if (prefixes.isEmpty()) {
        prefixes.insert("http://www.", 0x01);
        prefixes.insert("https://www.", 0x02);
        prefixes.insert("http://", 0x03);
        prefixes.insert("https://", 0x04);
        prefixes.insert("tel:", 0x05);
        prefixes.insert("mailto:", 0x06);
        prefixes.insert("ftp://anonymous:anonymous@", 0x07);
        prefixes.insert("ftp://ftp.", 0x08);
        prefixes.insert("ftps://", 0x09);
        prefixes.insert("sftp://", 0x0a);
        prefixes.insert("smb://", 0x0b);
        prefixes.insert("nfs://", 0x0c);
        prefixes.insert("ftp://", 0x0d);
        prefixes.insert("file://", 0x1d);
    }

    QByteArray payload = uri.toUtf8();
    QString prefix;
    foreach (const QString &candidate, prefixes.keys()) {
        if (uri.startsWith(candidate) && candidate.size() > prefix.size()) {
            prefix = candidate;
        }
    }
    unsigned char code = 0;
    if (!prefix.isEmpty()) {
        payload = payload.remove(0, prefix.size());
        code = prefixes[prefix];
    }
    payload.prepend(code);
    return generateRecord("U", payload, first, last, id);
}

NDEFGenerator::Record::~Record()
{
    delete d_ptr;
}

QByteArray NDEFGenerator::data() const
{
    const NDEFGeneratorPrivate *d = d_ptr;
    QByteArray result;
    foreach (const Record &record, d->records) {
        if (record.mimeType().isEmpty() && !record.mimeData().isEmpty()) {
            qWarning("MIME data non-empty, but MIME type is not set - not writing record");
            continue;
        }
        bool first = d->records.first() == record;
        bool last = d->records.last() == record;
        if (!record.uri().isEmpty()) {
            result.append(d->generateUriRecord(record.uri(), first, last, QByteArray()));
        } else if (!record.mimeType().isEmpty()) {
            result.append(d->generateRecord(record.mimeType().toUtf8(), record.mimeData(), first, last,
                                            QByteArray()));
        }
    }
    return result;
}

NDEFGenerator::Record::Record(const QString &uri)
    : d_ptr(new RecordPrivate)
{
    d_ptr->uri = uri;
}

QString NDEFGenerator::Record::uri() const
{
    return d_ptr->uri;
}

NDEFGenerator::Record::Record(const QString &mimeType, const QByteArray &mimeData)
    : d_ptr(new RecordPrivate)
{
    d_ptr->mimeType = mimeType;
    d_ptr->mimeData = mimeData;
}

bool NDEFGenerator::Record::operator==(const NDEFGenerator::Record &other) const
{
    bool same = false;
#ifndef NON_MATCHING
    if (uri() == other.uri()) {
        same = true;
#else
    if (!uri().isEmpty() || !other.uri().isEmpty()) {
        same = uri() == other.uri();
#endif
    } else if (mimeType() == other.mimeType() && mimeData() == other.mimeData()) {
        same = true;
    }
    return same;
}

NDEFGenerator::Record::Record(const NDEFGenerator::Record &other)
    : d_ptr(new RecordPrivate)
{
    *d_ptr = *other.d_ptr;
}

QString NDEFGenerator::Record::mimeType() const
{
    return d_ptr->mimeType;
}

NDEFGenerator::NDEFGenerator(QObject *parent)
    : QObject(parent),
      d_ptr(new NDEFGeneratorPrivate)
{
}

NDEFGenerator::~NDEFGenerator()
{
    delete d_ptr;
}

void NDEFGenerator::addRecord(const NDEFGenerator::Record &record)
{
    d_ptr->records.append(record);
}

QByteArray NDEFGeneratorPrivate::generateRecord(const QByteArray &type, const QByteArray &payload, bool first,
                                                bool last, const QByteArray &id) const
{
    QByteArray result;
    quint8 header = (first ? 0x80 : 0) | (last ? 0x40 : 0)
            | (payload.size() < 256 ? 0x10 : 0) | (id.size() != 0 ? 0x08 : 0);
    QDataStream stream(&result, QIODevice::WriteOnly);
    if (type == "Sp" || type == "U") {
        header |= 0x01;
    } else if (QString(type).split("/").count() == 2) {
        header |= 0x02;
    }
    stream << header;
    stream << quint8(type.size());
    if (payload.size() < 256) {
        stream << quint8(payload.size());
    } else {
        stream << payload.size();
    }
    if (id.size() != 0) {
        stream << quint8(id.size());
    }
    stream.writeRawData(type.constData(), type.size());
    if (id.size() != 0) {
        stream.writeRawData(id.constData(), id.size());
    }
    stream.writeRawData(payload.constData(), payload.size());
    return result;
}

QByteArray NDEFGenerator::Record::mimeData() const
{
    return d_ptr->mimeData;
}

void NDEFGenerator::clear()
{
    d_ptr->records.clear();
}
