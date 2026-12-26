#include "internetstatisticsreporter.h"
#include "internetstatisticsreporter_p.h"

namespace ConnUi {

InternetStatisticsReporter::InternetStatisticsReporter(QObject *parent)
    : QObject(parent),
      d_ptr(new InternetStatisticsReporterPrivate(this))
{
}

InternetStatisticsReporter::~InternetStatisticsReporter()
{
}

void InternetStatisticsReporter::start(int interval)
{
    d_ptr->start(interval);
}

void InternetStatisticsReporter::stop()
{
    d_ptr->stop();
}

}
