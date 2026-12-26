#ifndef INTERNETACCESSPOINTEDITORINTERFACE_H
#define INTERNETACCESSPOINTEDITORINTERFACE_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>

namespace ConnUi {

class InternetAccessPointEditorInterface : public QObject
{
    Q_OBJECT

public:
    virtual ~InternetAccessPointEditorInterface() {}
    virtual void validate(bool, bool) const {  }    // body is a guess
    virtual void validateAdvancedSettings(bool) const {  }    // body is a guess
    virtual void mandatoryValuesProvided() const {  }    // body is a guess

signals:
    void forgetActivated();
    void advancedSettingsActivated();
    void mandatoryValuesProvidedChanged(bool provided);

public slots:
    void saveChanges();

private:
    // members: see notes
};

}

#endif
