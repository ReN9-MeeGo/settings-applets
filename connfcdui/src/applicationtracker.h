#ifndef APPLICATIONTRACKER_H
#define APPLICATIONTRACKER_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>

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
    void currentForegroundApplicationPid() const;    // ?

private:
    // members: see notes
};

}

#endif
