#ifndef DATETIMEPANEL_H
#define DATETIMEPANEL_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <MLocale>
#include <MWidgetController>
#include <QDateTime>
#include <QFlags>
#include <QList>
#include <QString>
#include <Qt>

class QGraphicsItem;

class Q_DECL_EXPORT DateTimePanel : public MWidgetController    // sizeof 0x20
{
    Q_OBJECT

public:
    explicit DateTimePanel(QGraphicsItem *);
    DateTimePanel();
    DateTimePanel(const QDateTime &, MLocale::DateType, MLocale::TimeType, QGraphicsItem *);
    DateTimePanel(const QDateTime &, MLocale::DateType, MLocale::TimeType);
    virtual ~DateTimePanel();

signals:
    void clicked();
    void timeChanged();
    void localeUpdated();

protected slots:
    virtual void updateData(const QList<const char*> &modifications);

private slots:
    void qmTimeOrSettingsChanged();

public:
    void setTime(const QDateTime &);
    void setAm(bool);
    void time();    // ?
    void isAm();    // ?
    void setAmStyle(QString);
    void setPmStyle(QString);
    void setTimeStyle(QString);
    void setAmAlignment(QFlags<Qt::AlignmentFlag>);
    void setCustomDateFormat(const QString &);
    void setIcuCustomDateFormat(bool);
    void isClock12h();    // ?

private:
    // members: see notes
};

#endif
