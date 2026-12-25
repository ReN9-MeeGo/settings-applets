#ifndef BUSINESSLOGIC_H
#define BUSINESSLOGIC_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>

class BusinessLogic : public QObject
{
    Q_OBJECT

public:
    enum NumberFormat { NumberFormat_0 };    // values unknown

public:
    BusinessLogic();
    virtual ~BusinessLogic();

signals:
    void regionChanged();
    void settingsChanged();

private slots:
    void regionChangedSlot();
    void timeoutSlot();
    void settingsChangedSlot();

public:
    void timeExample() const;    // ?
    void currencyExample(double) const;    // ?
    void instance();    // ?
    void setRegion(const QString &);
    void setNumberFormat(BusinessLogic::NumberFormat);
    void setLcNumeric(const QString &);
    void getNumberFormatEndonymList() const;    // ?
    void setLcTime(const QString &);
    void setLcCollate(const QString &);
    void setLcMonetary(const QString &);
    void getRegion() const;    // ?
    void getLcTime() const;    // ?
    void getLcCollate() const;    // ?
    void getLcNumeric() const;    // ?
    void getLcMonetary() const;    // ?
    void dateExample() const;    // ?
    void numberExample(double) const;    // ?

private:
    // members: see notes
};

#endif
