#ifndef INTERNETSTATISTICSREPORTER_H
#define INTERNETSTATISTICSREPORTER_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>

namespace ConnUi {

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
    // members: see notes
};

}

#endif
