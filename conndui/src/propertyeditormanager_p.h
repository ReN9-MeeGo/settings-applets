#ifndef PROPERTYEDITORMANAGER_P_H
#define PROPERTYEDITORMANAGER_P_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>

class MButton;

namespace ConnUi {

class PropertyEditorManagerPrivate : public QObject
{
    Q_OBJECT

public:
    virtual ~PropertyEditorManagerPrivate();

public slots:
    void widgetDestroyed(QObject *object);
    void comboBoxIndexChanged(const QString &text);
    void buttonGroupContainerButtonClicked(MButton *button);
    void textEditTextChanged();
    void mappedTextEditTextChanged();
    void buttonToggled(bool checked);

private:
    // members: see notes
};

}

#endif
