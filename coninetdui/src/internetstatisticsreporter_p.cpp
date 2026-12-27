#include "internetstatisticsreporter_p.h"
#include "internetstatisticsreporter.h"
#include <dbusdispatcher.h>
#include <icd/dbus_api.h>
#include <QTimer>

namespace ConnUi {

void InternetStatisticsReporterPrivate::signalReceived(const QString &interface, const QString &signal,
                                                       const QList<QVariant> &args)
{
    if (interface != ICD_DBUS_API_INTERFACE || signal != ICD_DBUS_API_STATISTICS_SIG) {
        qWarning("Wrong signal");
        return;
    }
    if (!timer || !timer->isActive()) {
        qWarning("Statistics signal received when not running");
        return;
    }
#ifndef NON_MATCHING
    if (args.size() != 1 && args.size() != 10) {
#else
    if (args.size() != 10) {
#endif
        qWarning("Statistics signal from ICd2 contained wrong number of arguments: %d", args.size());
        return;
    }
    emit q_ptr->statistics(args.at(6).toUInt(), args.at(7).toInt(), args.at(8).toUInt(), args.at(9).toUInt());
}

InternetStatisticsReporterPrivate::InternetStatisticsReporterPrivate(InternetStatisticsReporter *q)
    : QObject(q),
      q_ptr(q)
{
    dispatcher = new DBusDispatcher(ICD_DBUS_API_INTERFACE, ICD_DBUS_API_PATH, ICD_DBUS_API_INTERFACE, this);
    connect(dispatcher, SIGNAL(signalReceived(QString,QString,QList<QVariant>)),
            this, SLOT(signalReceived(QString,QString,QList<QVariant>)));
    connect(dispatcher, SIGNAL(callReply(QString,QList<QVariant>,QString)),
            this, SLOT(callReply(QString,QList<QVariant>,QString)));
    timer = new QTimer(this);
    connect(timer, SIGNAL(timeout()), this, SLOT(sendStatisticsRequest()));
}

void InternetStatisticsReporterPrivate::start(int interval)
{
    if (!timer->isActive()) {
        sendStatisticsRequest();
        timer->start(interval * 1000);
    }
}

void InternetStatisticsReporterPrivate::sendStatisticsRequest()
{
    if (!dispatcher->callAsynchronous(ICD_DBUS_API_STATISTICS_REQ)) {
        qWarning("icd2 statistics request failed");
    }
}

InternetStatisticsReporterPrivate::~InternetStatisticsReporterPrivate()
{
}

void InternetStatisticsReporterPrivate::stop()
{
    timer->stop();
}

void InternetStatisticsReporterPrivate::callReply(const QString &, const QList<QVariant> &, const QString &error)
{
    if (!error.isEmpty()) {
        qWarning("Error while requesting internet statistics, error=%s", error.toAscii().constData());
    }
}

}
