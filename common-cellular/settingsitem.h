#ifndef SETTINGSITEM_H
#define SETTINGSITEM_H

#include <MWidgetController>
#include <QString>

class MButton;
class MHelpButton;
class MImageWidget;
class MLabel;
class MProgressIndicator;
class QGraphicsItem;
class QGraphicsLayout;
class QGraphicsLinearLayout;
class QGraphicsWidget;

// list item with optional icon, switch, spinner and help button
class SettingsItem : public MWidgetController    // sizeof 0x40
{
    Q_OBJECT
    Q_PROPERTY(QString title READ title WRITE setTitle)
    Q_PROPERTY(QString subtitle READ subtitle WRITE setSubtitle)

public:
    // the names are guesses, the values are not
    enum ItemStyle {
        SingleTitle = 0,
        TitleWithSubtitle = 1,
        IconWithTitle = 2,
        IconWithTitleAndSubtitle = 3,
        SwitchWithTitle = 4,
        SwitchWithTitleAndSubtitle = 5,
        IconSwitchWithTitle = 6,
        IconSwitchWithTitleAndSubtitle = 7
    };

    explicit SettingsItem(SettingsItem::ItemStyle style = SingleTitle, QGraphicsItem *parent = 0);
    virtual ~SettingsItem();

    virtual void setImageWidget(MImageWidget *imageWidget);
    virtual MImageWidget *imageWidget();
    virtual MHelpButton *infoButton();

    bool isSpinning();
    MButton *button();
    void setTitle(const QString &title);
    void wrapSingleTitle();
    MLabel *titleLabelWidget();
    void setSubtitle(const QString &subtitle);
    MLabel *subtitleLabelWidget();
    QString title();
    QString subtitle();

public slots:
    virtual void setSpinner(bool on);
    void showButton();
    void startSpinning();

protected:
    virtual QGraphicsLayout *createLayout();
    virtual QGraphicsLinearLayout *spinnerPlaceHolder();
    virtual QGraphicsLinearLayout *helpPlaceHolder();
    virtual void setTitleStretchFactor(int factor);
    virtual QGraphicsWidget *createSpacer();

    bool hasIcon();
    bool hasSwitch();
    void deleteSpinner();
    SettingsItem::ItemStyle itemStyle() const;

private:
    SettingsItem::ItemStyle m_style;               // 0x1c
    MLabel *m_titleLabel;                          // 0x20
    MLabel *m_subtitleLabel;                       // 0x24
    MImageWidget *m_image;                         // 0x28
    MButton *m_button;                             // 0x2c
    MProgressIndicator *m_spinner;                 // 0x30
    QGraphicsLinearLayout *m_spinnerPlaceHolder;   // 0x34
    MHelpButton *m_infoButton;                     // 0x38
    QGraphicsLinearLayout *m_helpPlaceHolder;      // 0x3c
};

#endif
