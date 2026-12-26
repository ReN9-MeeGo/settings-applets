#ifndef INTERNETADVANCEDSETTINGSWIDGET_H
#define INTERNETADVANCEDSETTINGSWIDGET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <DcpWidget>

namespace ConnUi {

class InternetAccessPoint;
class InternetAccessPointEditorInterface;

class InternetAdvancedSettingsWidget : public DcpWidget
{
    Q_OBJECT

public:
    InternetAdvancedSettingsWidget(const InternetAccessPoint &, InternetAccessPointEditorInterface *);
    virtual ~InternetAdvancedSettingsWidget();
    virtual bool back();

public:
    void initWidget();    // ?

private:
    // members: see notes
};

}

#endif
