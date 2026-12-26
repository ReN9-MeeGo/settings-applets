#ifndef PROPERTYEDITORMANAGER_P_H
#define PROPERTYEDITORMANAGER_P_H

#include "propertyeditormanager.h"
#include <QMap>
#include <QObject>
#include <QStringList>
#include <QVariant>

class MButton;
class QSignalMapper;

namespace ConnUi {

class PropertyEditorManagerPrivate : public QObject    // sizeof 0x28
{
    Q_OBJECT

public:
    PropertyEditorManagerPrivate(PropertyEditorManager *manager, const QVariantMap &properties);
    PropertyEditorManagerPrivate(PropertyEditorManager *manager, QObject *object);
    virtual ~PropertyEditorManagerPrivate();

    QVariant value(const QString &property) const;
    void setValue(const QString &property, const QVariant &value);
    QString property(QObject *widget);
    void addWidget(MWidget *widget, const QString &property);
    void addWidget(MWidget *widget, ValueKeyMapperIf *mapper);

    MWidget *createTextEdit(const QString &property);
    MWidget *createNumberEdit(const QString &property);
    MWidget *createButton(const QString &property);
    MWidget *createChoice(const QString &property, const QStringList &texts, const QVariantList &values);

public slots:
    void widgetDestroyed(QObject *object);
    void comboBoxIndexChanged(const QString &text);
    void buttonGroupContainerButtonClicked(MButton *button);
    void textEditTextChanged();
    void mappedTextEditTextChanged();
    void buttonToggled(bool checked);

private:
    inline void mapWidget(MWidget *widget);

public:
    PropertyEditorManager *manager;    // 0x8
    QMap<QObject *, QString> widgets;    // 0xc
    QMap<QObject *, ValueKeyMapperIf *> mappers;    // 0x10
    QVariantMap properties;    // 0x14
    QObject *object;    // 0x18
    QMap<QString, QVariantMap> choices;    // 0x1c
    QSignalMapper *signalMapper;    // 0x20
    int buttonGroupLimit;    // 0x24
};

}

#endif
