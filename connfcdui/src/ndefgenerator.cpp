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

QByteArray NDEFGeneratorPrivate::generateUriRecord(const QString &uri, bool first, bool last,
                                                   const QByteArray &id) const
{
    // Abbreviation codes of the NFC Forum URI record type.
    static QMap<QString, unsigned char> prefixes;
    if (prefixes.isEmpty()) {
        prefixes["http://www."] = 0x01;
        prefixes["https://www."] = 0x02;
        prefixes["http://"] = 0x03;
        prefixes["https://"] = 0x04;
        prefixes["tel:"] = 0x05;
        prefixes["mailto:"] = 0x06;
        prefixes["ftp://anonymous:anonymous@"] = 0x07;
        prefixes["ftp://ftp."] = 0x08;
        prefixes["ftps://"] = 0x09;
        prefixes["sftp://"] = 0x0a;
        prefixes["smb://"] = 0x0b;
        prefixes["nfs://"] = 0x0c;
        prefixes["ftp://"] = 0x0d;
        prefixes["file://"] = 0x1d;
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

QByteArray NDEFGeneratorPrivate::generateRecord(const QByteArray &type, const QByteArray &payload, bool first,
                                                bool last, const QByteArray &id) const
{
    QByteArray result;
    quint8 header = 0;
    if (first) {
        header |= 0x80;
    }
    if (last) {
        header |= 0x40;
    }
    if (payload.size() < 256) {
        header |= 0x10;
    }
    if (id.size() != 0) {
        header |= 0x08;
    }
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

void NDEFGenerator::addRecord(const NDEFGenerator::Record &record)
{
    d_ptr->records.append(record);
}

void NDEFGenerator::clear()
{
    d_ptr->records.clear();
}

NDEFGenerator::Record::~Record()
{
    delete d_ptr;
}

bool NDEFGenerator::Record::operator==(const NDEFGenerator::Record &other) const
{
    return uri() == other.uri() || (mimeType() == other.mimeType() && mimeData() == other.mimeData());
}

NDEFGenerator::Record::Record(const QString &mimeType, const QByteArray &mimeData)
    : d_ptr(new RecordPrivate)
{
    d_ptr->mimeType = mimeType;
    d_ptr->mimeData = mimeData;
}

NDEFGenerator::Record::Record(const NDEFGenerator::Record &other)
    : d_ptr(new RecordPrivate)
{
    *d_ptr = *other.d_ptr;
}

NDEFGenerator::Record::Record(const QString &uri)
    : d_ptr(new RecordPrivate)
{
    d_ptr->uri = uri;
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

QByteArray NDEFGenerator::Record::mimeData() const
{
    return d_ptr->mimeData;
}

QString NDEFGenerator::Record::mimeType() const
{
    return d_ptr->mimeType;
}

QString NDEFGenerator::Record::uri() const
{
    return d_ptr->uri;
}
