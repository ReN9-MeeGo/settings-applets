#ifndef LOCATIONSETTINGSWIDGET_H
#define LOCATIONSETTINGSWIDGET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <DcpStylableWidget>

class DcpWidget;
class MApplicationWindow;

class LocationSettingsWidget : public DcpStylableWidget    // sizeof 0x48
{
    Q_OBJECT

public:
    enum PageType { PageType_0 };    // values unknown

public:
    explicit LocationSettingsWidget(DcpWidget *);
    virtual ~LocationSettingsWidget();

public:
    void initWidget();    // ?
    void appear(MApplicationWindow *, LocationSettingsWidget::PageType);    // ?
    void changeWidgetPage(int);    // ?

private:
    // members: see notes
};

#endif
