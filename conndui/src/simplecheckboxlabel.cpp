#include "simplecheckboxlabel.h"
#include <MHelpButton>
#include <MLabel>
#include <MLayout>
#include <MLinearLayoutPolicy>
#include <MProgressIndicator>

namespace ConnUi {

class SimpleCheckBoxLabelPrivate
{
public:
    SimpleCheckBoxLabelPrivate()
        : layout(0), policy(0), progressPolicy(0), label(0), helpButton(0), progressIndicator(0),
          showProgress(false), button(0), infoLabel(0) {}

    MLayout *layout;
    MLinearLayoutPolicy *policy;    // 0x4
    MLinearLayoutPolicy *progressPolicy;    // 0x8
    MLabel *label;    // 0xc
    MHelpButton *helpButton;    // 0x10
    MProgressIndicator *progressIndicator;    // 0x14
    bool showProgress;    // 0x18
    MButton *button;    // 0x1c
    MLabel *infoLabel;    // 0x20
};

SimpleCheckBoxLabel::SimpleCheckBoxLabel(MButton *button, const QString &label, MTheme::ViewType buttonType,
                                         QGraphicsItem *parent)
    : MWidgetController(parent),
      d_ptr(new SimpleCheckBoxLabelPrivate)
{
    setStyleName("CommonPanel");
    d_ptr->button = button;
    d_ptr->layout = new MLayout;
    d_ptr->layout->setContentsMargins(0, 0, 0, 0);
    setLayout(d_ptr->layout);
    d_ptr->policy = new MLinearLayoutPolicy(d_ptr->layout, Qt::Horizontal);
    d_ptr->label = new MLabel(label);
    d_ptr->label->setWordWrap(true);
    d_ptr->label->setStyleName("CommonSingleTitle");
    if (!d_ptr->button->isCheckable()) {
        d_ptr->button->setCheckable(true);
    }
    d_ptr->button->setViewType(buttonType);
    if (buttonType == MButton::switchType) {
        d_ptr->button->setStyleName("CommonRightSwitch");
        d_ptr->policy->addItem(d_ptr->label, Qt::AlignLeft | Qt::AlignVCenter);
        d_ptr->policy->addItem(d_ptr->button, Qt::AlignCenter);
    } else {
        d_ptr->policy->addItem(d_ptr->button, Qt::AlignCenter);
        d_ptr->policy->addItem(d_ptr->label, Qt::AlignLeft | Qt::AlignVCenter);
    }
}

void SimpleCheckBoxLabel::setHelpPageId(QString pageId)
{
    if (!pageId.isEmpty()) {
        if (!d_ptr->helpButton) {
            d_ptr->helpButton = new MHelpButton(pageId);
            d_ptr->helpButton->setViewType(MButton::iconType);
            d_ptr->helpButton->setIconID("icon-s-description-inverse");
            d_ptr->policy->insertItem(1, d_ptr->helpButton, Qt::AlignRight | Qt::AlignVCenter);
        } else {
            d_ptr->helpButton->setPageID(pageId);
        }
    } else if (d_ptr->helpButton) {
        delete d_ptr->helpButton;
        d_ptr->helpButton = 0;
    }
}

void SimpleCheckBoxLabel::setInfoText(const QString &text)
{
    SimpleCheckBoxLabelPrivate *d = d_ptr;
    if (!d->infoLabel) {
        d->infoLabel = new MLabel;
        d->infoLabel->setWordWrap(true);
        d->infoLabel->setStyleName("CommonSubText");
        MWidget *widget = new MWidget;
        MLayout *layout = new MLayout;
        layout->setContentsMargins(0, 0, 0, 0);
        widget->setLayout(layout);
        MLinearLayoutPolicy *policy = new MLinearLayoutPolicy(layout, Qt::Vertical);
        policy->addItem(d->label);
        policy->addItem(d->infoLabel);
        d->policy->removeItem(d->label);
        d->policy->insertItem(0, widget);
    }
    d->infoLabel->setText(text);
    setStyleName("CommonLargePanel");
    layout()->invalidate();
}

void SimpleCheckBoxLabel::setShowProgressIndicator(bool show)
{
    if (show) {
        if (!d_ptr->progressPolicy) {
            d_ptr->progressPolicy = new MLinearLayoutPolicy(d_ptr->layout, Qt::Horizontal);
            d_ptr->progressPolicy->addItem(d_ptr->label, Qt::AlignLeft | Qt::AlignVCenter);
            if (d_ptr->helpButton) {
                d_ptr->progressPolicy->addItem(d_ptr->helpButton, Qt::AlignRight | Qt::AlignVCenter);
            }
        }
        if (!d_ptr->progressIndicator) {
            d_ptr->progressIndicator = new MProgressIndicator(0, MProgressIndicator::spinnerType);
            d_ptr->progressIndicator->setStyleName("CommonListItemSpinnerInverted");
            d_ptr->progressIndicator->setUnknownDuration(true);
            d_ptr->progressPolicy->addItem(d_ptr->progressIndicator, Qt::AlignCenter);
        }
        d_ptr->showProgress = true;
        d_ptr->progressPolicy->activate();
    } else if (d_ptr->showProgress && d_ptr->progressIndicator) {
        d_ptr->showProgress = false;
        d_ptr->policy->activate();
    }
}

SimpleCheckBoxLabel::~SimpleCheckBoxLabel()
{
    delete d_ptr;
    d_ptr = 0;
}

}
