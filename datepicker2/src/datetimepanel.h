#ifndef DATETIMEPANEL_H
#define DATETIMEPANEL_H

#include <MLocale>
#include <MWidgetController>
#include <QDateTime>
#include <QList>
#include <QString>
#include "datetimepanelmodel.h"

class DateTimePanelPrivate;
class QGraphicsItem;

class Q_DECL_EXPORT DateTimePanel : public MWidgetController    // sizeof 0x20
{
    Q_OBJECT
    M_CONTROLLER(DateTimePanel)

public:
    DateTimePanel(const QDateTime &dateTime, MLocale::DateType dateType, MLocale::TimeType timeType);
    DateTimePanel(const QDateTime &dateTime, MLocale::DateType dateType, MLocale::TimeType timeType,
                  QGraphicsItem *parent);
    DateTimePanel();
    explicit DateTimePanel(QGraphicsItem *parent);
    virtual ~DateTimePanel();

    void setTime(const QDateTime &dateTime);
    void setAm(bool am);
    const QDateTime &time();
    bool isAm();
    void setAmStyle(QString style);
    void setPmStyle(QString style);
    void setTimeStyle(QString style);
    void setAmAlignment(Qt::Alignment alignment);
    void setCustomDateFormat(const QString &format);
    void setIcuCustomDateFormat(bool icu);
    bool isClock12h();

signals:
    void clicked();
    void timeChanged();
    void localeUpdated();

protected slots:
    virtual void updateData(const QList<const char*> &modifications);

private slots:
    void qmTimeOrSettingsChanged();

private:
    Q_DECLARE_PRIVATE(DateTimePanel)

    DateTimePanelPrivate *d_ptr;    // 0x1c, not set by the constructors without a time
};

#endif
