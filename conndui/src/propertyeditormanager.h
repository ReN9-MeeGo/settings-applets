#ifndef PROPERTYEDITORMANAGER_H
#define PROPERTYEDITORMANAGER_H

// PR1.3 has widgetForProperty(), the header of the SDK does not.

#include <QObject>
#include <QStringList>
#include <QVariant>
#include "connduicommon_export.h"

class QAbstractItemModel;
class MWidget;

namespace ConnUi {

class PropertyEditorManagerPrivate;

class ValueKeyMapperIf
{
public:
    virtual ~ValueKeyMapperIf() {}

    virtual QString key() const = 0;
    virtual QVariant value() const = 0;
    virtual QStringList invalidKeys() const = 0;
};

class CONNDUICOMMON_EXPORT PropertyEditorManager : public QObject    // sizeof 0xc
{
    Q_OBJECT
    Q_PROPERTY(int buttonGroupLimit READ buttonGroupLimit WRITE setButtonGroupLimit)

public:
    enum { DefaultButtonGroupLimit = 3 };

    PropertyEditorManager(const QVariantMap &initialProperties, QObject *parent = 0);
    PropertyEditorManager(QObject *propertyObject, QObject *parent = 0);
    virtual ~PropertyEditorManager();

    MWidget *createEditor(const QString &property, QVariant::Type propertyType = QVariant::Invalid);
    MWidget *createEditor(const QString &property, const QStringList &texts, const QVariantList &values);
    MWidget *createEditor(const QString &property, const QVariant &trueValue, const QVariant &falseValue);

    bool bindEditor(MWidget *widget, const QString &property, QVariant::Type propertyType = QVariant::Invalid);
    bool bindEditor(MWidget *widget, const QString &property, const QAbstractItemModel *model, int column = 0);
    bool bindEditor(MWidget *widget, ValueKeyMapperIf *mapper);

    QVariantMap properties() const;
    QVariant propertyValue(const QString &property) const;
    void setPropertyValue(const QString &property, const QVariant &value);
    void setPropertyValueWithNotification(const QString &property, const QVariant &value);
    MWidget *widgetForProperty(const QString &property) const;

    int buttonGroupLimit() const;
    void setButtonGroupLimit(int limit);

signals:
    void propertyChanged(const QString &property);

private:
    Q_DISABLE_COPY(PropertyEditorManager)
    PropertyEditorManagerPrivate *d_ptr;    // 0x8
    friend class PropertyEditorManagerPrivate;
};

}

#endif
