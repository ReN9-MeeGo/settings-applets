#ifndef INTERNETSTATISTICSREPORTER_H
#define INTERNETSTATISTICSREPORTER_H

#include <QObject>

namespace ConnUi {

class InternetStatisticsReporterPrivate;

class InternetStatisticsReporter : public QObject    // sizeof 0xc
{
    Q_OBJECT

public:
    explicit InternetStatisticsReporter(QObject *);
    virtual ~InternetStatisticsReporter();

signals:
    void statistics(uint time, int signal, uint txBytes, uint rxBytes);

public slots:
    void start(int interval);
    void stop();

private:
    friend class InternetStatisticsReporterPrivate;
    InternetStatisticsReporterPrivate *d_ptr;
};

}

#endif
