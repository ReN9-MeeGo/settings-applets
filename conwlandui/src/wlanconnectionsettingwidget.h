#ifndef WLANCONNECTIONSETTINGWIDGET_H
#define WLANCONNECTIONSETTINGWIDGET_H

#include <MWidget>
#include <QMap>
#include <QString>
#include <QVariant>

class MLabel;
class MLinearLayoutPolicy;
class MTextEdit;
class QGraphicsWidget;

namespace ConnUi {

class InternetAccessPoint;
class PropertyEditorManager;
class SSIDTextEdit;
class SimpleFrame;
class WlanSecurityWidget;

class WlanConnectionSettingWidgetPrivate    // sizeof 0x2c
{
public:
    explicit WlanConnectionSettingWidgetPrivate(InternetAccessPoint *iap)
        : iap(iap),
          manager(0),
          securityWidget(0),
          policy(0),
          autoConnectWidget(0),
          networkModeWidget(0),
          autoConnectVisible(false),
          networkModeVisible(false),
          nameEdit(0),
          ssidEdit(0),
          followName(false),
          autoConnectLabel(0)
    {
    }

    ~WlanConnectionSettingWidgetPrivate()
    {
        delete autoConnectWidget;
        autoConnectWidget = 0;
        delete networkModeWidget;
        networkModeWidget = 0;
    }

    void updateAutoConnectVisibility();
    void updateNetworkModeVisibility();
    MWidget *wrapWithHelpButton(QGraphicsWidget *widget, QString link);
    MWidget *createFramePanel(SimpleFrame *frame);

    InternetAccessPoint *iap;
    PropertyEditorManager *manager;
    WlanSecurityWidget *securityWidget;
    MLinearLayoutPolicy *policy;
    MWidget *autoConnectWidget;
    MWidget *networkModeWidget;
    bool autoConnectVisible;    // 0x18
    bool networkModeVisible;
    MTextEdit *nameEdit;
    SSIDTextEdit *ssidEdit;    // only for a new network
    bool followName;    // the SSID follows the connection name
    MLabel *autoConnectLabel;
};

class WlanConnectionSettingWidget : public MWidget
{
    Q_OBJECT

public:
    WlanConnectionSettingWidget(InternetAccessPoint *iap, PropertyEditorManager *manager, MWidget *parent);
    virtual ~WlanConnectionSettingWidget();

signals:
    void advancedButtonClicked();
    void forgetButtonClicked();

private slots:
    void propertyChanged(const QString &property);
    void connectionNameEditFocused();
    void nameChanged();

public:
    QMap<QString, QVariant> properties() const;
    void initWidget();

private:
    WlanConnectionSettingWidgetPrivate *d_ptr;    // 0x1c
};

}

#endif
