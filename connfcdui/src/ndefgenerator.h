#ifndef NDEFGENERATOR_H
#define NDEFGENERATOR_H

#include <QByteArray>
#include <QList>
#include <QObject>
#include <QString>

class NDEFGeneratorPrivate;

class NDEFGenerator : public QObject    // sizeof 0xc
{
    Q_OBJECT

    class RecordPrivate;

public:
    // Either a URI or MIME data.
    class Record
    {
    public:
        explicit Record(const QString &uri);
        Record(const QString &mimeType, const QByteArray &mimeData);
        Record(const NDEFGenerator::Record &other);
        virtual ~Record();
        QString uri() const;
        QString mimeType() const;
        QByteArray mimeData() const;
        bool operator==(const NDEFGenerator::Record &other) const;

    private:
        RecordPrivate *d_ptr;    // 0x4
    };

    explicit NDEFGenerator(QObject *parent = 0);
    virtual ~NDEFGenerator();

public slots:
    void clear();

public:
    QByteArray data() const;
    void addRecord(const NDEFGenerator::Record &record);

private:
    NDEFGeneratorPrivate *d_ptr;    // 0x8
};

class NDEFGeneratorPrivate
{
public:
    QByteArray generateUriRecord(const QString &uri, bool first, bool last, const QByteArray &id) const;
    QByteArray generateRecord(const QByteArray &type, const QByteArray &payload, bool first, bool last,
                              const QByteArray &id) const;

    QList<NDEFGenerator::Record> records;    // 0x0
};

#endif
