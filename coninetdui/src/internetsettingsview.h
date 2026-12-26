#ifndef INTERNETSETTINGSVIEW_H
#define INTERNETSETTINGSVIEW_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MWidget>

class QGraphicsItem;

namespace ConnUi {

class InetSettingsModel;

class InternetSettingsViewPrivate;

class InternetSettingsView : public MWidget
{
    Q_OBJECT

public:
    InternetSettingsView(InetSettingsModel *model, QGraphicsItem *parent = 0);
    virtual ~InternetSettingsView();
    virtual void initWidget();    // ?

signals:
    void editConnectionsClicked();
    void connectToClicked();
    void createNewConnectionClicked();
    void dataCountersClicked();

private:
    InternetSettingsViewPrivate *d_ptr;
};

}

#endif
