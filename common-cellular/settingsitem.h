#ifndef SETTINGSITEM_H
#define SETTINGSITEM_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <MWidgetController>
#include <QString>

class MImageWidget;
class QGraphicsItem;

class SettingsItem : public MWidgetController    // sizeof 0x40
{
    Q_OBJECT
    Q_PROPERTY(QString title READ title WRITE setTitle)
    Q_PROPERTY(QString subtitle READ subtitle WRITE setSubtitle)

public:
    enum ItemStyle { ItemStyle_0 };    // values unknown

public:
    SettingsItem(SettingsItem::ItemStyle, QGraphicsItem *);
    virtual ~SettingsItem();
    virtual void setImageWidget(MImageWidget *);    // ?
    virtual void imageWidget();    // ?
    virtual void infoButton();    // ?

public slots:
    virtual void setSpinner(bool on);
    void showButton();
    void startSpinning();

public:
    virtual void createLayout();    // ?
    virtual void spinnerPlaceHolder();    // ?
    virtual void helpPlaceHolder();    // ?
    virtual void setTitleStretchFactor(int);    // ?
    virtual void createSpacer();    // ?

public:
    void isSpinning();    // ?
    void button();    // ?
    void setTitle(const QString &);
    void wrapSingleTitle();    // ?
    void titleLabelWidget();    // ?
    void setSubtitle(const QString &);
    void subtitleLabelWidget();    // ?
    QString title();
    QString subtitle();
    void hasIcon();    // ?
    void hasSwitch();    // ?
    void deleteSpinner();    // ?
    void itemStyle() const;    // ?

private:
    // members: see notes
};

#endif
