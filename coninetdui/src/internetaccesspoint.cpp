#include "internetaccesspoint.h"
#include "internetaccesspoint_p.h"
#include "internetaccesspointfactory.h"
#include <QStringList>

namespace ConnUi {

InternetAccessPoint::InternetAccessPoint()
    : QObject(0),
      d_ptr(new InternetAccessPointPrivate(QString(), 0))
{
}

InternetAccessPoint::InternetAccessPoint(const QList<QVariant> &configuration)
    : QObject(0),
      d_ptr(new InternetAccessPointPrivate(configuration))
{
}

InternetAccessPoint::InternetAccessPoint(const QString &id, ConnectivitySettings *settings, QObject *parent)
    : QObject(parent),
      d_ptr(new InternetAccessPointPrivate(id, settings))
{
}

InternetAccessPoint::~InternetAccessPoint()
{
    delete d_ptr;
    d_ptr = 0;
}

InternetAccessPoint::InternetAccessPoint(const InternetAccessPoint &other)
    : QObject(other.parent()),
      d_ptr(new InternetAccessPointPrivate(*other.d_ptr))
{
}

InternetAccessPoint &InternetAccessPoint::operator=(const InternetAccessPoint &other)
{
    if (this != &other) {
        delete d_ptr;
        d_ptr = new InternetAccessPointPrivate(*other.d_ptr);
    }
    return *this;
}

bool InternetAccessPoint::operator==(const InternetAccessPoint &other) const
{
    return *d_ptr == *other.d_ptr;
}

bool InternetAccessPoint::operator<(const InternetAccessPoint &other) const
{
    return d_ptr->id() < other.d_ptr->id();
}

void InternetAccessPoint::setData(const QList<QVariant> &data)
{
    d_ptr->valid = true;
    d_ptr->data = data;
}

QString InternetAccessPoint::type() const
{
    return d_ptr->type();
}

QString InternetAccessPoint::id() const
{
    return d_ptr->id();
}

QString InternetAccessPoint::name() const
{
    return d_ptr->name();
}

bool InternetAccessPoint::isAutoConnect() const
{
    return d_ptr->isAutoConnect();
}

bool InternetAccessPoint::isKnown() const
{
    return d_ptr->isKnown();
}

int InternetAccessPoint::priority() const
{
    return d_ptr->priority();
}

QVariant InternetAccessPoint::property(const QString &key) const
{
    return d_ptr->property(key);
}

void InternetAccessPoint::setProperty(const QString &key, const QVariant &value)
{
    QString realKey = d_ptr->aliases[key];
    if (realKey.isEmpty()) {
        realKey = key;
    }
    d_ptr->setProperty(realKey, value);
}

QMap<QString, QVariant> InternetAccessPoint::properties() const
{
    return d_ptr->properties();
}

void InternetAccessPoint::setProperties(const QMap<QString, QVariant> &properties)
{
    foreach (QString key, properties.keys()) {
        setProperty(key, properties.value(key));
    }
}

void InternetAccessPoint::setDefaults(const QMap<QString, QVariant> &defaults)
{
    d_ptr->defaults = defaults;
}

void InternetAccessPoint::setPropertyAliases(const QHash<QString, QString> &aliases)
{
    d_ptr->aliases = aliases;
}

void InternetAccessPoint::connect()
{
    InternetAccessPointFactory factory;
    if (!factory.configureForConnection(this)) {
        return;
    }
    d_ptr->connect();
}

void InternetAccessPoint::disconnect()
{
    d_ptr->disconnect();
}

void InternetAccessPoint::deleteConfiguration()
{
    if (d_ptr->deleteConfiguration()) {
        emit configurationDeleted();
    }
}

QString InternetAccessPoint::imageName(int signalStrength) const
{
    InternetAccessPointFactory factory;
    return factory.dataImageName(d_ptr->data, signalStrength);
}

QString InternetAccessPoint::securityImageName() const
{
    InternetAccessPointFactory factory;
    return factory.dataSecurityImageName(d_ptr->data);
}

bool InternetAccessPoint::isValid() const
{
    return d_ptr->valid;
}

const QList<QVariant> &InternetAccessPoint::data() const
{
    return d_ptr->data;
}

}
