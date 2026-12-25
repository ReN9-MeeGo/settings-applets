#ifndef STORAGEIF_H
#define STORAGEIF_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QList>
#include <QObject>
#include <QVariant>
#include "storagekeys.h"
#include "datacountersettings.h"

class StorageIf : public QObject    // sizeof 0xc
{
    Q_OBJECT

public:
    StorageIf(QList<StorageKeys::KeyId> const &, QObject *);
    virtual ~StorageIf();

signals:
    void valueChanged(int key, QVariant value);

private slots:
    void keyValueChanged();

public:
    void setValue(StorageKeys::KeyId, QVariant);
    void value(StorageKeys::KeyId, QVariant);    // ?

private:
    // members: see notes
};

#endif
