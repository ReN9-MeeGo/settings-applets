#ifndef BUSINESSLOGIC_H
#define BUSINESSLOGIC_H

#include <MGConfItem>
#include <QObject>
#include <QStringList>
#include <QTimer>

class MLocale;

//! The settings of the applet and examples for them.
class BusinessLogic : public QObject    // sizeof 0x78
{
    Q_OBJECT

public:
    enum NumberFormat {
        Latin = 0,
        Arabic = 1
    };

    static BusinessLogic *instance();

    virtual ~BusinessLogic();

    void setRegion(const QString &region);
    QString getRegion() const;

    void setNumberFormat(BusinessLogic::NumberFormat format);
    //! The same number in each of the formats
    QStringList getNumberFormatEndonymList() const;

    void setLcTime(const QString &locale);
    void setLcCollate(const QString &locale);
    void setLcNumeric(const QString &locale);
    void setLcMonetary(const QString &locale);
    QString getLcTime() const;
    QString getLcCollate() const;
    QString getLcNumeric() const;
    QString getLcMonetary() const;

    QString dateExample() const;
    QString timeExample() const;
    QString numberExample(double number) const;
    QString currencyExample(double amount) const;

signals:
    void regionChanged();
    void settingsChanged();

private slots:
    void regionChangedSlot();
    void timeoutSlot();
    void settingsChangedSlot();

private:
    BusinessLogic();

    MLocale *locale;                // 0x8
    QTimer settingsTimer;           // 0xc
    MGConfItem regionItem;          // 0x24
    MGConfItem userRegionItem;      // 0x30
    MGConfItem userNumberItem;      // 0x3c
    MGConfItem lcTimeItem;          // 0x48
    MGConfItem lcCollateItem;       // 0x54
    MGConfItem lcNumericItem;       // 0x60
    MGConfItem lcMonetaryItem;      // 0x6c
};

#endif
