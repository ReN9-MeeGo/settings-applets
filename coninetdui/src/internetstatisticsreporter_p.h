#ifndef INTERNETSTATISTICSREPORTER_P_H
#define INTERNETSTATISTICSREPORTER_P_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QList>
#include <QObject>
#include <QString>
#include <QVariant>

namespace ConnUi {

class InternetStatisticsReporter;

class InternetStatisticsReporterPrivate : public QObject    // sizeof 0x14
{
    Q_OBJECT

public:
    explicit InternetStatisticsReporterPrivate(InternetStatisticsReporter *);
    virtual ~InternetStatisticsReporterPrivate();

public slots:
    void start(int interval);
    void stop();

private slots:
    void sendStatisticsRequest();
    void signalReceived(const QString &interface, const QString &signal, const QList<QVariant> &args);
    void callReply(const QString &method, const QList<QVariant> &args, const QString &error);

private:
    // members: see notes
};

}

#endif
