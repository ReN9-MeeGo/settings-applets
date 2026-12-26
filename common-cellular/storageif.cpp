#include "storageif.h"

#include <MGConfItem>
#include "debug.h"

static inline QString keyPath(StorageKeys::KeyId key)
{
    QString path;
    switch (key) {
    case StorageKeys::RoamingPermission:
        path = RoamingPermission;
        break;
    case StorageKeys::RestrictedMode:
        path = RestrictedMode;
        break;
    case StorageKeys::RestrictedModeRoaming:
        path = RestrictedModeRoaming;
        break;
    case StorageKeys::HomeTxBytes:
        path = HomeTxBytes;
        break;
    case StorageKeys::HomeRxBytes:
        path = HomeRxBytes;
        break;
    case StorageKeys::HomePeriod:
        path = HomePeriod;
        break;
    case StorageKeys::HomePeriodUi:
        path = HomePeriodUi;
        break;
    case StorageKeys::HomeLastReset:
        path = HomeLastReset;
        break;
    case StorageKeys::RoamingTxBytes:
        path = RoamingTxBytes;
        break;
    case StorageKeys::RoamingRxBytes:
        path = RoamingRxBytes;
        break;
    case StorageKeys::RoamingPeriod:
        path = RoamingPeriod;
        break;
    case StorageKeys::RoamingPeriodUi:
        path = RoamingPeriodUi;
        break;
    case StorageKeys::RoamingLastReset:
        path = RoamingLastReset;
        break;
    }
    return path;
}

// NONMATCHING: the compiler puts this, i and the GOT address in other registers
StorageIf::StorageIf(const QList<StorageKeys::KeyId> &keys, QObject *parent) :
    QObject(parent)
{
    for (int i = 0; i < keys.count(); ++i) {
        StorageKeys::KeyId key = keys.at(i);
        TRACE << key;
        MGConfItem *item = new MGConfItem(keyPath(key), this);
        if (item) {
            connect(item, SIGNAL(valueChanged()), this, SLOT(keyValueChanged()));
            m_items.insert(key, item);
        }
    }
}

void StorageIf::setValue(StorageKeys::KeyId key, QVariant value)
{
    TRACE << key << value;
    if (m_items.contains(key))
        m_items.value(key)->set(value);
}

QVariant StorageIf::value(StorageKeys::KeyId key, QVariant def)
{
    TRACE << key << def;
    QVariant ret(def);
    if (m_items.contains(key)) {
        ret = m_items.value(key)->value();
        TRACE << "stored:" << ret << "def:" << def;
        if (ret.isNull())
            ret = def;
    } else {
        TRACE << "no such key:" << key;
    }
    return ret;
}

void StorageIf::keyValueChanged()
{
    TRACE;
    MGConfItem *item = dynamic_cast<MGConfItem *>(sender());
    emit valueChanged(m_items.key(item), item->value());
}

StorageIf::~StorageIf()
{
    TRACE;
}
