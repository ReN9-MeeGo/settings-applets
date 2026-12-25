#ifndef MYNOKIAWIDGET_H
#define MYNOKIAWIDGET_H

#include <DcpWidget>

class MButton;
class MLabel;
class MLayout;
class MLinearLayoutPolicy;
class MyNokiaBusinessLogic;
class SpinnerWidget;

//! The page of the applet: description, subscribe switch and the terms button.
class MyNokiaWidget : public DcpWidget // sizeof 0x44
{
    Q_OBJECT

public:
    explicit MyNokiaWidget(QGraphicsWidget *parent = 0);
    virtual ~MyNokiaWidget();

protected:
    virtual void retranslateUi();

private slots:
    void conditionsActivated();
    void subscribeButtonToggled(bool state);
    void smsSent(bool success);
    void enableToggleButton(bool enable);
    void smsSendingYes();
    void smsSendingNo();

private:
    void createContent();
    MLabel *addLabel(MLinearLayoutPolicy *policy, const char *frameStyle, const char *labelStyle);
    void setBusy(bool busy);

    MLabel *titleLabel;             // 0x20
    MyNokiaBusinessLogic *logic;    // 0x24
    MLabel *descriptionLabel;       // 0x28
    MLabel *subscribeLabel;         // 0x2c
    MButton *subscribeButton;       // 0x30
    MButton *termsButton;           // 0x34
    SpinnerWidget *spinner;         // 0x38
    MLayout *mainLayout;            // 0x3c
    bool created;                   // 0x40
};

#endif
