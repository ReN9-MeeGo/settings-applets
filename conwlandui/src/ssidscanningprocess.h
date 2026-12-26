#ifndef SSIDSCANNINGPROCESS_H
#define SSIDSCANNINGPROCESS_H

#include <QObject>
#include <QString>

namespace ConnUi {

class SSIDScanningProcessPrivate;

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
    friend class SSIDScanningProcessPrivate;
    SSIDScanningProcessPrivate *d_ptr;
};

}

#endif
