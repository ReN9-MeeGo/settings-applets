#ifndef APPLICATIONTRACKER_H
#define APPLICATIONTRACKER_H

#include <QObject>
#include <QString>

class QDBusInterface;

namespace ConnUi {

class ApplicationTracker : public QObject    // sizeof 0x10
{
    Q_OBJECT

public:
    explicit ApplicationTracker(QObject *);
    virtual ~ApplicationTracker();

private slots:
    void notify(const QString &binary, const QString &group, const QString &argv1, uint pid);

public:
    uint currentForegroundApplicationPid() const;

private:
    QDBusInterface *interface;    // 0x8
    uint foregroundPid;           // 0xc
};

}

#endif
