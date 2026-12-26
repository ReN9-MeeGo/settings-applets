#ifndef SSIDSCANNINGPROCESS_H
#define SSIDSCANNINGPROCESS_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>

namespace ConnUi {

class SSIDScanningProcess : public QObject
{
    Q_OBJECT

public:
    explicit SSIDScanningProcess(QObject *);
    virtual ~SSIDScanningProcess();

signals:
    void error(const QString &message);
    void found(uint capabilities);

public slots:
    bool start(QString ssid);

private:
    // members: see notes
};

}

#endif
