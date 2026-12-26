#ifndef WLANCONNECTIONSETTINGWIDGET_H
#define WLANCONNECTIONSETTINGWIDGET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MWidget>
#include <QString>

class QGraphicsWidget;

namespace ConnUi {

class InternetAccessPoint;
class PropertyEditorManager;
class SimpleFrame;

class WlanConnectionSettingWidgetPrivate
{

public:
    void updateAutoConnectVisibility();    // ?
    void updateNetworkModeVisibility();    // ?
    void wrapWithHelpButton(QGraphicsWidget *, QString);    // ?
    void createFramePanel(SimpleFrame *);    // ?

private:
    // members: see notes
};

class WlanConnectionSettingWidget : public MWidget
{
    Q_OBJECT

public:
    WlanConnectionSettingWidget(InternetAccessPoint *, PropertyEditorManager *, MWidget *);
    virtual ~WlanConnectionSettingWidget();

signals:
    void advancedButtonClicked();
    void forgetButtonClicked();

private slots:
    void propertyChanged(const QString &property);
    void connectionNameEditFocused();
    void nameChanged();

public:
    void properties() const;    // ?
    void initWidget();    // ?

private:
    // members: see notes
};

}

#endif
