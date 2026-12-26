#ifndef NETWORKPOSITIONINGCONTAINER_H
#define NETWORKPOSITIONINGCONTAINER_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MContainer>
#include <QString>

class QGraphicsItem;

class NetworkPositioningContainer : public MContainer    // sizeof 0x4c
{
    Q_OBJECT

public:
    explicit NetworkPositioningContainer(QGraphicsItem *parent = 0);
    virtual ~NetworkPositioningContainer();
    virtual void createContent();    // ?

signals:
    void positioningSwitchButtonClicked(bool checked);

public slots:
    void onLocationSettingsSwitchButtonToggled(bool checked);
    void onLocationSettingsChanged(QString key);

public:
    void buildPortraitLayout();    // ?
    void buildLandscapeLayout();    // ?

private:
    // members: see notes
};

#endif
