#ifndef INTERNETACCESSPOINTEDITORINTERFACE_H
#define INTERNETACCESSPOINTEDITORINTERFACE_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QString>
#include <QList>
#include <QObject>

class MWidget;

namespace ConnUi {

class InternetAccessPointEditorInterface : public QObject
{
    Q_OBJECT

public:
    enum ValidationResult { Valid = 0, Invalid = 1, CannotSave = 2 };

    virtual ~InternetAccessPointEditorInterface() {}
    // names from the plugins in /usr/lib/conniaptype, return types are guesses
    virtual QString editorTitle() = 0;
    virtual MWidget *editorWidget(MWidget *parent) const = 0;
    virtual QList<MWidget *> advancedSettingsEditorWidgets(MWidget *parent) const = 0;
    virtual ValidationResult validate(bool, bool) const { return Valid; }
    virtual ValidationResult validateAdvancedSettings(bool) const { return Valid; }
    virtual bool mandatoryValuesProvided() const { return true; }

signals:
    void forgetActivated();
    void advancedSettingsActivated();
    void mandatoryValuesProvidedChanged(bool provided);

public slots:
    virtual void saveChanges() = 0;

private:
    // members: see notes
};

}

#endif
