#include "connectivitysettings.h"
#include <QDebug>
#include <QStringList>
#include <stdlib.h>
#include <string.h>

namespace ConnUi {

class ConnectivitySettingsPrivate
{
public:
    ConnectivitySettingsPrivate(ConnectivitySettings::Type type, const QString &id, ConnectivitySettings *q);

    static void notify(ConnSettingsType type, const char *id, const char *key, ConnSettingsValue *value,
                       void *userData);
    QVariant convertList(const QVariantList &list) const;

    QString id;
    ConnectivitySettings::Type type;    // 0x4
    ConnSettings *context;    // 0x8
    ConnectivitySettings *q_ptr;    // 0xc
};

ConnectivitySettings::ConnectivitySettings(Type type)
    : QObject(),
      d_ptr(new ConnectivitySettingsPrivate(type, QString(), this))
{
}

void ConnectivitySettingsPrivate::notify(ConnSettingsType type, const char *, const char *key, ConnSettingsValue *,
                                         void *userData)
{
    ConnectivitySettingsPrivate *d = static_cast<ConnectivitySettingsPrivate *>(userData);
    if (d && d->type == (ConnectivitySettings::Type)type) {
        QString changedKey(key);
        emit d->q_ptr->valueChanged(changedKey);
    }
}

bool ConnectivitySettings::idExists(const QString &id)
{
    if (d_ptr->id.isEmpty()) {
        return conn_settings_id_exists((ConnSettingsType)d_ptr->type, id.toUtf8().data());
    }
    return get(id).isValid();
}

ConnectivitySettings::~ConnectivitySettings()
{
    if (d_ptr->context) {
        conn_settings_del_notify(d_ptr->context);
        conn_settings_close(d_ptr->context);
        d_ptr->context = 0;
    }
    delete d_ptr;
}

ConnectivitySettings::ConnectivitySettings(Type type, const QString &id)
    : QObject(),
      d_ptr(new ConnectivitySettingsPrivate(type, id, this))
{
}

void ConnectivitySettings::remove()
{
    if (conn_settings_remove(d_ptr->context)) {
        qWarning("Unable to remove IAP %s", d_ptr->id.toUtf8().constData());
    }
}

QStringList ConnectivitySettings::getAllKeys() const
{
    QStringList result;
    if (d_ptr->context) {
        char **keys = conn_settings_list_keys(d_ptr->context);
        if (keys) {
            for (int i = 0; keys[i]; i++) {
                result.append(keys[i]);
                free(keys[i]);
            }
            free(keys);
        }
    }
    return result;
}

QVariant ConnectivitySettings::get(const QString &key) const
{
    ConnSettingsValue *value = conn_settings_get(d_ptr->context, key.toUtf8().constData());
    if (!value) {
        return QVariant();
    }

    QVariant result;
    switch (value->type) {
    case CONN_SETTINGS_VALUE_INVALID:
        break;
    case CONN_SETTINGS_VALUE_STRING:
        result = QVariant(QString::fromUtf8(value->value.string_val));
        break;
    case CONN_SETTINGS_VALUE_INT:
        result = QVariant(value->value.int_val);
        break;
    case CONN_SETTINGS_VALUE_DOUBLE:
        result = QVariant(value->value.double_val);
        break;
    case CONN_SETTINGS_VALUE_BOOL:
        result = QVariant(value->value.bool_val != 0);
        break;
    case CONN_SETTINGS_VALUE_LIST: {
        QVariantList list;
        ConnSettingsValue **values = 0;
        int error = conn_settings_get_list(d_ptr->context, key.toUtf8().constData(), &values);
        if (error) {
            qWarning("Error while reading %s", key.toAscii().constData());
        } else {
            for (int i = 0; values[i]; i++) {
                switch (values[i]->type) {
                case CONN_SETTINGS_VALUE_INVALID:
                    list.append(QVariant());
                    break;
                case CONN_SETTINGS_VALUE_STRING:
                    list.append(QVariant(QString::fromUtf8(values[i]->value.string_val)));
                    break;
                case CONN_SETTINGS_VALUE_INT:
                    list.append(QVariant(values[i]->value.int_val));
                    break;
                case CONN_SETTINGS_VALUE_DOUBLE:
                    list.append(QVariant(values[i]->value.double_val));
                    break;
                case CONN_SETTINGS_VALUE_BOOL:
                    list.append(QVariant(values[i]->value.bool_val));
                    break;
                default:
                    qWarning("UnKnown value type");
                }
            }
        }
        result = d_ptr->convertList(list);
        conn_settings_values_destroy(values);
        break;
    }
    case CONN_SETTINGS_VALUE_BYTE_ARRAY:
        result = QVariant(QByteArray((const char *)value->value.byte_array.val, value->value.byte_array.len));
        break;
    default:
        qWarning("UnKnown value type");
    }
    conn_settings_value_destroy(value);
    return result;
}

inline QVariant ConnectivitySettingsPrivate::convertList(const QVariantList &list) const
{
    if (list.isEmpty()) {
        return list;
    }
    QVariant::Type type = list.at(0).type();
    if (type == QVariant::Int || type == QVariant::UInt) {
        QByteArray bytes;
        foreach (QVariant value, list) {
            unsigned char byte = value.toInt();
            if ((value.type() != QVariant::Int && value.type() != QVariant::UInt) || byte != value.toInt()) {
                return list;
            }
            bytes.append(byte);
        }
        return bytes;
    } else if (type == QVariant::String) {
        QStringList strings;
        foreach (QVariant value, list) {
            if (value.type() != QVariant::String) {
                return list;
            }
            strings.append(value.toString());
        }
        return strings;
    }
    return list;
}

// NONMATCHING: two stack slots are swapped, two shared tails split elsewhere (bisim equal)
ConnectivitySettings::Error ConnectivitySettings::set(const QString &key, QVariant value)
{
    if (!value.isValid()) {
        return (Error)conn_settings_unset(d_ptr->context, key.toUtf8().constData());
    }

    switch (value.type()) {
    case QVariant::String:
        return (Error)conn_settings_set_string(d_ptr->context, key.toUtf8().constData(),
                                               value.toString().toUtf8().data());
    case QVariant::Int:
        return (Error)conn_settings_set_int(d_ptr->context, key.toUtf8().constData(), value.toInt());
    case QVariant::Double:
        return (Error)conn_settings_set_double(d_ptr->context, key.toUtf8().constData(), value.toDouble());
    case QVariant::Bool:
        return (Error)conn_settings_set_bool(d_ptr->context, key.toUtf8().constData(), value.toBool());
    case QVariant::StringList: {
        if (value.toStringList().isEmpty()) {
            return (Error)conn_settings_set_list(d_ptr->context, key.toUtf8().constData(), 0, 0,
                                                 CONN_SETTINGS_VALUE_STRING);
        }
        QStringList strings = value.toStringList();
        char **list = new char *[strings.count()];
        int i = 0;
        foreach (QString string, strings) {
            // As in the original: the byte array is already gone when its data is copied.
            char *data = string.toUtf8().data();
            list[i] = new char[strlen(data) + 1];
            strcpy(list[i], data);
            i++;
        }
        Error error = (Error)conn_settings_set_list(d_ptr->context, key.toUtf8().constData(), list, strings.count(),
                                                    CONN_SETTINGS_VALUE_STRING);
        for (int i = 0; i < strings.count(); i++) {
            delete[] list[i];
        }
        delete[] list;
        return error;
    }
    case QVariant::ByteArray:
        return (Error)conn_settings_set_byte_array(d_ptr->context, key.toUtf8().constData(),
                                                   (unsigned char *)value.toByteArray().data(),
                                                   value.toByteArray().size());
    case QVariant::List: {
        QVariantList values = value.toList();
        if (values.count() > 0) {
            QVariant::Type type = values.at(0).type();
            if (values.count() > 1) {
                foreach (const QVariant &v, values) {
                    if (v.type() != type) {
                        return NotSupported;
                    }
                }
            }
            if (type == QVariant::Int) {
                int *list = new int[values.count()];
                int i = 0;
                foreach (const QVariant &v, values) {
                    list[i] = v.toInt();
                    i++;
                }
                Error error = (Error)conn_settings_set_list(d_ptr->context, key.toUtf8().constData(), list,
                                                            values.count(), CONN_SETTINGS_VALUE_INT);
                delete[] list;
                return error;
            }
        }
        return NotSupported;
    }
    default:
        break;
    }
    return NotSupported;
}

QStringList ConnectivitySettings::getAllIds() const
{
    QStringList result;
    char **ids = conn_settings_list_ids((ConnSettingsType)d_ptr->type);
    if (ids) {
        for (int i = 0; ids[i]; i++) {
            result.append(ids[i]);
            free(ids[i]);
        }
        free(ids);
    }
    return result;
}

inline ConnectivitySettingsPrivate::ConnectivitySettingsPrivate(ConnectivitySettings::Type type, const QString &id,
                                                                ConnectivitySettings *q)
    : id(id),
      type(type),
      q_ptr(q)
{
    if (id.isEmpty()) {
        context = conn_settings_open((ConnSettingsType)type, 0);
    } else {
        context = conn_settings_open((ConnSettingsType)type, id.toUtf8().constData());
    }
    if (!context) {
        qWarning() << "Failed to open connsettings for " << id;
    }
    if (!conn_settings_add_notify(context, (ConnSettingsNotifyFunc *)notify, this)) {
        qWarning("Unable to add notify for connectivity settings");
    }
}

}
