#ifndef INTERNETSETTINGSVIEW_H
#define INTERNETSETTINGSVIEW_H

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
    virtual void initWidget();

signals:
    void editConnectionsClicked();
    void connectToClicked();
    void createNewConnectionClicked();
    void dataCountersClicked();

private:
    friend class InternetSettingsViewPrivate;
    InternetSettingsViewPrivate *d_ptr;
};

}

#endif
