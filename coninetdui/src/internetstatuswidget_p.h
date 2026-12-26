#ifndef INTERNETSTATUSWIDGET_P_H
#define INTERNETSTATUSWIDGET_P_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>

namespace ConnUi {

class InternetAccessPoint;

class InternetStatusWidgetPrivate : public QObject    // sizeof 0x54
{
    Q_OBJECT

public:
    explicit InternetStatusWidgetPrivate(QObject *);
    virtual ~InternetStatusWidgetPrivate();

public slots:
    void updateIcon();
    void updateNameLabel();
    void connecting(const InternetAccessPoint &);
    void disconnected(const InternetAccessPoint &);
    void connected(const InternetAccessPoint &);
    void valueChanged(const QString &);
    void statistics(uint, int, uint, uint);
    void clearWidgets();
    void updateStatusReporter();
    void connectionStatusTimeout();

private:
    // members: see notes
};

}

#endif
