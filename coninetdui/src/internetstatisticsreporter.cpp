#include "internetstatisticsreporter.h"
#include "internetstatisticsreporter_p.h"

namespace ConnUi {

void InternetStatisticsReporter::stop()
{
    d_ptr->stop();
}

void InternetStatisticsReporter::start(int interval)
{
    d_ptr->start(interval);
}

InternetStatisticsReporter::~InternetStatisticsReporter()
{
}

InternetStatisticsReporter::InternetStatisticsReporter(QObject *parent)
    : QObject(parent),
      d_ptr(new InternetStatisticsReporterPrivate(this))
{
}

}
