#ifndef NDEFGENERATOR_H
#define NDEFGENERATOR_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>

class QByteArray;

class NDEFGenerator : public QObject
{
    Q_OBJECT

public:
    enum Record { Record_0 };    // values unknown

public:
    explicit NDEFGenerator(QObject *);
    virtual ~NDEFGenerator();

public slots:
    void clear();

public:
    void data() const;    // ?
    void addRecord(const NDEFGenerator::Record &);    // ?

private:
    // members: see notes
};

class NDEFGeneratorPrivate
{

public:
    void generateUriRecord(const QString &, bool, bool, const QByteArray &) const;    // ?
    void generateRecord(const QByteArray &, const QByteArray &, bool, bool, const QByteArray &) const;    // ?

private:
    // members: see notes
};

#endif
