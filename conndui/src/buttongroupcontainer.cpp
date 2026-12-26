#include "buttongroupcontainer.h"
#include <MButton>
#include <MButtonGroup>
#include <MLayout>
#include <MLinearLayoutPolicy>

namespace ConnUi {

class ButtonGroupContainerPrivate
{
public:
    ButtonGroupContainerPrivate()
        : fixedMode(false), fixedModeOrientation(Qt::Vertical), buttonGroup(0), layout(0), landscapePolicy(0),
          portraitPolicy(0), buttonSizePolicy(QSizePolicy::Ignored, QSizePolicy::Fixed) {}

    bool fixedMode;
    Qt::Orientation fixedModeOrientation;    // 0x4
    QList<MButton *> buttons;    // 0x8
    MButtonGroup *buttonGroup;    // 0xc
    MLayout *layout;    // 0x10
    MLinearLayoutPolicy *landscapePolicy;    // 0x14
    MLinearLayoutPolicy *portraitPolicy;    // 0x18
    QSizePolicy buttonSizePolicy;    // 0x1c
};

QString ButtonGroupContainer::selectedText() const
{
    MButton *button = selectedButton();
    if (button) {
        return button->text();
    }
    return "";
}

ButtonGroupContainer::ButtonGroupContainer(QGraphicsItem *parent)
    : MWidgetController(parent),
      d_ptr(new ButtonGroupContainerPrivate)
{
    setViewType("background");
    setStyleName("ButtonGroupContainer");
}

MButton *ButtonGroupContainer::button(int index) const
{
    return d_ptr->buttons.at(index);
}

ButtonGroupContainer::~ButtonGroupContainer()
{
    foreach (MButton *button, d_ptr->buttons) {
        delete button;
    }
    delete d_ptr;
}

bool ButtonGroupContainer::isFixedModeEnabled() const
{
    return d_ptr->fixedMode;
}

void ButtonGroupContainer::setFixedModeOrientation(Qt::Orientation orientation)
{
    d_ptr->fixedModeOrientation = orientation;
    if (d_ptr->fixedMode && d_ptr->layout) {
        d_ptr->portraitPolicy->setOrientation(orientation);
    }
}

void ButtonGroupContainer::addButton(const QString &text, bool selected)
{
    MButton *button = new MButton(text);
    button->setSizePolicy(d_ptr->buttonSizePolicy);
    button->setCheckable(true);
    button->setChecked(selected);
    button->setObjectName(text);
    addButton(button);
}

MButton *ButtonGroupContainer::button(const QString &text) const
{
    foreach (MButton *button, d_ptr->buttons) {
        if (button->text() == text) {
            return button;
        }
    }
    return 0;
}

void ButtonGroupContainer::setSelectedText(const QString &text)
{
    foreach (MButton *button, d_ptr->buttons) {
        if (button->text() == text && !button->isChecked()) {
            button->toggle();
        }
    }
}

void ButtonGroupContainer::addButton(MButton *button)
{
    if (!d_ptr->layout) {
        d_ptr->layout = new MLayout;
        d_ptr->layout->setContentsMargins(0, 0, 0, 0);
        setLayout(d_ptr->layout);
        d_ptr->portraitPolicy = new MLinearLayoutPolicy(d_ptr->layout, Qt::Vertical);
        d_ptr->portraitPolicy->setSpacing(0);
        d_ptr->portraitPolicy->setNotifyWidgetsOfLayoutPositionEnabled(true);
        if (!d_ptr->fixedMode) {
            d_ptr->landscapePolicy = new MLinearLayoutPolicy(d_ptr->layout, Qt::Horizontal);
            d_ptr->landscapePolicy->setSpacing(0);
            d_ptr->landscapePolicy->setNotifyWidgetsOfLayoutPositionEnabled(true);
            d_ptr->layout->setLandscapePolicy(d_ptr->landscapePolicy);
            d_ptr->layout->setPortraitPolicy(d_ptr->portraitPolicy);
        } else {
            d_ptr->portraitPolicy->setOrientation(d_ptr->fixedModeOrientation);
        }
    }
    if (!d_ptr->buttonGroup) {
        d_ptr->buttonGroup = new MButtonGroup(this);
    }
    button->setViewType(MButton::groupType);
    d_ptr->buttons.append(button);
    d_ptr->portraitPolicy->addItem(button);
    if (!d_ptr->fixedMode) {
        d_ptr->landscapePolicy->addItem(button);
    }
    d_ptr->buttonGroup->addButton(button);
    connect(d_ptr->buttonGroup, SIGNAL(buttonClicked(MButton*)), this, SIGNAL(buttonClicked(MButton*)));
}

void ButtonGroupContainer::setFixedModeEnabled(bool enabled)
{
    if (d_ptr->fixedMode == enabled) {
        return;
    }
    if (d_ptr->layout && !enabled) {
        qWarning("ButtonGroupContainer: Unable to disable fixed mode when the layout is created");
        return;
    }
    d_ptr->fixedMode = enabled;
    if (d_ptr->layout && d_ptr->fixedMode) {
        d_ptr->portraitPolicy->activate();
        d_ptr->portraitPolicy->setOrientation(d_ptr->fixedModeOrientation);
        if (d_ptr->landscapePolicy) {
            d_ptr->layout->setLandscapePolicy(0);
            d_ptr->layout->setPortraitPolicy(0);
            delete d_ptr->landscapePolicy;
            d_ptr->landscapePolicy = 0;
        }
    }
}

MButton *ButtonGroupContainer::selectedButton() const
{
    foreach (MButton *button, d_ptr->buttons) {
        if (button->isChecked()) {
            return button;
        }
    }
    return 0;
}

}
