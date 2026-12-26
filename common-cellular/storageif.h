#ifndef STORAGEIF_H
#define STORAGEIF_H

#include <QHash>
#include <QList>
#include <QObject>
#include <QVariant>
#include "storagekeys.h"
#include "datacountersettings.h"

class MGConfItem;

// The GConf keys of the data counters and of the data connection.
class StorageIf : public QObject    // sizeof 0xc
{
    Q_OBJECT

public:
    StorageIf(const QList<StorageKeys::KeyId> &keys, QObject *parent);
    virtual ~StorageIf();

    void setValue(StorageKeys::KeyId key, QVariant value);
    QVariant value(StorageKeys::KeyId key, QVariant def);

signals:
    void valueChanged(int key, QVariant value);

private slots:
    void keyValueChanged();

private:
    QHash<StorageKeys::KeyId, MGConfItem *> m_items;    // 0x8
};

#endif
