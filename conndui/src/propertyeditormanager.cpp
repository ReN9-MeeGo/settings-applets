#include "propertyeditormanager_p.h"
#include "buttongroupcontainer.h"
#include <MButton>
#include <MComboBox>
#include <MTextEdit>
#include <QLocale>
#include <QRegExp>
#include <QSignalMapper>
#include <QStringListModel>

namespace ConnUi {

void PropertyEditorManagerPrivate::addWidget(MWidget *widget, ValueKeyMapperIf *mapper)
{
    mappers[qobject_cast<QObject *>(widget)] = mapper;
    mapWidget(widget);
}

inline void PropertyEditorManagerPrivate::mapWidget(MWidget *widget)
{
    if (!signalMapper) {
        signalMapper = new QSignalMapper(this);
        connect(signalMapper, SIGNAL(mapped(QObject *)), this, SLOT(widgetDestroyed(QObject *)));
    }
    connect(widget, SIGNAL(destroyed()), signalMapper, SLOT(map()));
    signalMapper->setMapping(widget, widget);
}

PropertyEditorManagerPrivate::PropertyEditorManagerPrivate(PropertyEditorManager *manager,
                                                           const QVariantMap &properties)
    : manager(manager),
      properties(properties),
      object(0),
      signalMapper(0),
      buttonGroupLimit(PropertyEditorManager::DefaultButtonGroupLimit)
{
}

void PropertyEditorManagerPrivate::addWidget(MWidget *widget, const QString &property)
{
    widgets[qobject_cast<QObject *>(widget)] = property;
    mapWidget(widget);
}

PropertyEditorManagerPrivate::PropertyEditorManagerPrivate(PropertyEditorManager *manager, QObject *object)
    : manager(manager),
      object(object),
      signalMapper(0),
      buttonGroupLimit(PropertyEditorManager::DefaultButtonGroupLimit)
{
}

PropertyEditorManagerPrivate::~PropertyEditorManagerPrivate()
{
    delete signalMapper;
}

PropertyEditorManager::PropertyEditorManager(const QVariantMap &initialProperties, QObject *parent)
    : QObject(parent),
      d_ptr(new PropertyEditorManagerPrivate(this, initialProperties))
{
}

PropertyEditorManager::PropertyEditorManager(QObject *propertyObject, QObject *parent)
    : QObject(parent),
      d_ptr(new PropertyEditorManagerPrivate(this, propertyObject))
{
}

PropertyEditorManager::~PropertyEditorManager()
{
    delete d_ptr;
    d_ptr = 0;
}

MWidget *PropertyEditorManager::createEditor(const QString &property, QVariant::Type propertyType)
{
    QVariant value = propertyValue(property);
    if (propertyType == QVariant::Invalid && value.isValid()) {
        propertyType = value.type();
    }
    if (propertyType == QVariant::Invalid) {
        propertyType = QVariant::String;
    }

    MWidget *widget;
    if (propertyType == QVariant::Bool) {
        widget = d_ptr->createButton(property);
    } else if (propertyType == QVariant::Int) {
        widget = d_ptr->createNumberEdit(property);
    } else {
        widget = d_ptr->createTextEdit(property);
    }
    bindEditor(widget, property, propertyType);
    widget->setObjectName(property);
    return widget;
}

MWidget *PropertyEditorManager::createEditor(const QString &property, const QStringList &texts,
                                             const QVariantList &values)
{
    QVariantMap choices;
    int i = 0;
    foreach (QString text, texts) {
        choices[text] = values.at(i);
        i++;
    }
    d_ptr->choices[property] = choices;
    MWidget *widget = d_ptr->createChoice(property, texts, values);
    d_ptr->addWidget(widget, property);
    widget->setObjectName(property);
    return widget;
}

MWidget *PropertyEditorManager::createEditor(const QString &property, const QVariant &trueValue,
                                             const QVariant &falseValue)
{
    QVariantMap choices;
    choices["true"] = trueValue;
    choices["false"] = falseValue;
    d_ptr->choices[property] = choices;
    MWidget *widget = d_ptr->createButton(property);
    MButton *button = qobject_cast<MButton *>(widget);
    if (button) {
        if (d_ptr->value(property) == trueValue) {
            button->setChecked(true);
        } else {
            button->setChecked(false);
        }
    }
    connect(button, SIGNAL(toggled(bool)), d_ptr, SLOT(buttonToggled(bool)));
    d_ptr->addWidget(widget, property);
    widget->setObjectName(property);
    return widget;
}

bool PropertyEditorManager::bindEditor(MWidget *widget, const QString &property, QVariant::Type propertyType)
{
    QVariant value = propertyValue(property);
    if (propertyType == QVariant::Invalid && value.isValid()) {
        propertyType = value.type();
    }
    if (propertyType == QVariant::Invalid) {
        propertyType = QVariant::String;
    }
    if (!value.isValid()) {
        d_ptr->setValue(property, QVariant(propertyType));
    } else if (!d_ptr->object) {
        d_ptr->properties[property].convert(propertyType);
    }

    MTextEdit *edit = qobject_cast<MTextEdit *>(widget);
    if (edit) {
        if (propertyType == QVariant::StringList) {
            edit->setText(value.toStringList().join(" "));
        } else if (propertyType == QVariant::Int) {
            QString text = QString("%L1").arg(value.toInt()).remove(QLocale().groupSeparator());
            edit->setText(text);
        } else {
            edit->setText(value.toString());
        }
        connect(edit, SIGNAL(textChanged()), d_ptr, SLOT(textEditTextChanged()));
    } else {
        MButton *button = qobject_cast<MButton *>(widget);
        if (button) {
            button->setCheckable(true);
            button->setChecked(value.toBool());
            connect(button, SIGNAL(toggled(bool)), d_ptr, SLOT(buttonToggled(bool)));
        } else {
            MComboBox *comboBox = qobject_cast<MComboBox *>(widget);
            if (comboBox) {
                for (int i = 0; i < comboBox->count(); i++) {
                    QString text = comboBox->itemText(i);
                    if (value.toString() == text) {
                        comboBox->setCurrentIndex(i);
                        break;
                    }
                }
                connect(comboBox, SIGNAL(currentIndexChanged(QString)), d_ptr, SLOT(comboBoxIndexChanged(QString)));
            } else {
                ButtonGroupContainer *container = qobject_cast<ButtonGroupContainer *>(widget);
                if (container) {
                    container->setSelectedText(value.toString());
                    connect(container, SIGNAL(buttonClicked(MButton *)), d_ptr,
                            SLOT(buttonGroupContainerButtonClicked(MButton *)));
                } else {
                    qWarning("Unsupported editor widget: %p", widget);
                    return false;
                }
            }
        }
    }
    d_ptr->addWidget(widget, property);
    return true;
}

MWidget *PropertyEditorManagerPrivate::createButton(const QString &)
{
    MButton *button = new MButton;
    button->setCheckable(true);
    return button;
}

bool PropertyEditorManager::bindEditor(MWidget *widget, const QString &property, const QAbstractItemModel *model,
                                       int column)
{
    QVariant value = propertyValue(property);
    MComboBox *comboBox = qobject_cast<MComboBox *>(widget);
    if (comboBox) {
        QVariantMap choices;
        for (int i = 0; i < comboBox->count(); i++) {
            QModelIndex index = model->index(i, column);
            choices[model->data(model->index(i, 0)).toString()] = model->data(index);
            if (value == model->data(index)) {
                comboBox->setCurrentIndex(i);
            }
        }
        d_ptr->choices[property] = choices;
        connect(comboBox, SIGNAL(currentIndexChanged(QString)), d_ptr, SLOT(comboBoxIndexChanged(QString)));
    } else {
        return false;
    }
    d_ptr->addWidget(widget, property);
    return true;
}

bool PropertyEditorManager::bindEditor(MWidget *widget, ValueKeyMapperIf *mapper)
{
    MTextEdit *edit = qobject_cast<MTextEdit *>(widget);
    if (edit) {
        connect(edit, SIGNAL(textChanged()), d_ptr, SLOT(mappedTextEditTextChanged()));
        d_ptr->addWidget(widget, mapper);
        return true;
    }
    return false;
}

QVariantMap PropertyEditorManager::properties() const
{
    return d_ptr->properties;
}

QVariant PropertyEditorManager::propertyValue(const QString &property) const
{
    return d_ptr->value(property);
}

void PropertyEditorManager::setPropertyValue(const QString &property, const QVariant &value)
{
    if (d_ptr->object) {
        d_ptr->object->setProperty(property.toLatin1(), value);
    } else {
        d_ptr->properties[property] = value;
    }
}

void PropertyEditorManager::setPropertyValueWithNotification(const QString &property, const QVariant &value)
{
    if (d_ptr->object) {
        d_ptr->object->setProperty(property.toLatin1(), value);
    } else {
        d_ptr->properties[property] = value;
    }
    emit propertyChanged(property);
}

MWidget *PropertyEditorManager::widgetForProperty(const QString &property) const
{
    return qobject_cast<MWidget *>(d_ptr->widgets.key(property));
}

int PropertyEditorManager::buttonGroupLimit() const
{
    return d_ptr->buttonGroupLimit;
}

void PropertyEditorManager::setButtonGroupLimit(int limit)
{
    d_ptr->buttonGroupLimit = limit;
}

QVariant PropertyEditorManagerPrivate::value(const QString &property) const
{
    if (object) {
        return object->property(property.toLatin1());
    }
    return properties.value(property);
}

// NONMATCHING: other registers (bisim equal)
void PropertyEditorManagerPrivate::setValue(const QString &property, const QVariant &value)
{
    QVariant newValue = value;
    if (choices.contains(property)) {
        QVariantMap map = choices[property];
        newValue = map.value(value.toString());
    }
    if (object) {
        object->setProperty(property.toLatin1(), newValue);
    } else {
        properties[property] = newValue;
    }
    emit manager->propertyChanged(property);
}

MWidget *PropertyEditorManagerPrivate::createTextEdit(const QString &)
{
    MTextEdit *edit = new MTextEdit(MTextEditModel::SingleLine, QString());
    edit->setInputMethodPredictionEnabled(false);
    edit->setInputMethodCorrectionEnabled(false);
    edit->setInputMethodAutoCapitalizationEnabled(false);
    return edit;
}

MWidget *PropertyEditorManagerPrivate::createNumberEdit(const QString &property)
{
    MTextEdit *edit = qobject_cast<MTextEdit *>(createTextEdit(property));
    edit->setContentType(M::NumberContentType);
    return edit;
}

MWidget *PropertyEditorManagerPrivate::createChoice(const QString &property, const QStringList &texts,
                                                    const QVariantList &values)
{
    QVariant current = value(property);
    int index = 0;
    foreach (QVariant value, values) {
        if (value == current) {
            break;
        }
        index++;
    }

    if (texts.count() <= buttonGroupLimit) {
        ButtonGroupContainer *container = new ButtonGroupContainer;
        int i = 0;
        foreach (QString text, texts) {
            if (i == index) {
                container->addButton(text, true);
            } else {
                container->addButton(text);
            }
            i++;
        }
        connect(container, SIGNAL(buttonClicked(MButton *)), this, SLOT(buttonGroupContainerButtonClicked(MButton *)));
        return container;
    } else {
        MComboBox *comboBox = new MComboBox;
        comboBox->setStyleName("CommonComboBox");
        QStringListModel *model = new QStringListModel(texts, this);
        comboBox->setItemModel(model);
        if (index < texts.count()) {
            comboBox->setCurrentIndex(index);
        }
        connect(comboBox, SIGNAL(currentIndexChanged(QString)), this, SLOT(comboBoxIndexChanged(QString)));
        return comboBox;
    }
}

QString PropertyEditorManagerPrivate::property(QObject *widget)
{
    return widgets[widget];
}

void PropertyEditorManagerPrivate::widgetDestroyed(QObject *object)
{
    if (mappers.contains(object)) {
        mappers.remove(object);
    } else {
        widgets.remove(object);
    }
    if (signalMapper) {
        signalMapper->removeMappings(object);
    }
}

void PropertyEditorManagerPrivate::comboBoxIndexChanged(const QString &text)
{
    QString name = property(sender());
    if (name.isEmpty()) {
        return;
    }
    setValue(name, text);
}

void PropertyEditorManagerPrivate::buttonGroupContainerButtonClicked(MButton *button)
{
    QString name = property(sender());
    if (name.isEmpty()) {
        return;
    }
    setValue(name, button->text());
}

void PropertyEditorManagerPrivate::textEditTextChanged()
{
    QString name = property(sender());
    if (name.isEmpty()) {
        return;
    }
    QString text = qobject_cast<MTextEdit *>(sender())->text();
    QVariant::Type type = value(name).type();
    if (type == QVariant::Int) {
        setValue(name, text.toInt());
    } else if (type == QVariant::ByteArray) {
        setValue(name, text.toAscii());
    } else if (type == QVariant::StringList) {
        QStringList list = text.split(QRegExp("[\\s,]"), QString::SkipEmptyParts);
        setValue(name, list);
    } else {
        setValue(name, text);
    }
}

void PropertyEditorManagerPrivate::mappedTextEditTextChanged()
{
    QObject *widget = sender();
    if (widget && mappers.contains(widget)) {
        ValueKeyMapperIf *mapper = mappers[widget];
        setValue(mapper->key(), mapper->value());
        foreach (QString key, mapper->invalidKeys()) {
            setValue(key, QVariant());
        }
    }
}

void PropertyEditorManagerPrivate::buttonToggled(bool checked)
{
    QString name = property(sender());
    if (name.isEmpty()) {
        return;
    }
    setValue(name, checked);
}

}
