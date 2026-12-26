#include "simpleframe.h"
#include "dividerheader.h"
#include <MLabel>
#include <MLayout>
#include <MLinearLayoutPolicy>
#include <MLocale>

namespace ConnUi {

class SimpleFramePrivate
{
public:
    SimpleFramePrivate();
    MWidget *createTitle();

    QString title;
    MWidget *content;
    MLabel *titleLabel;
};

SimpleFrame::SimpleFrame(const QString &title, MWidget *parent)
    : MWidget(parent),
      d_ptr(new SimpleFramePrivate)
{
    d_ptr->title = title;
}

void SimpleFrame::setTitle(const QString &title)
{
    d_ptr->title = title;
}

const QString &SimpleFrame::title() const
{
    return d_ptr->title;
}

MWidget *SimpleFramePrivate::createTitle()
{
    titleLabel = new MLabel(title);
    titleLabel->setWordWrap(true);

    MWidgetController *controller = qobject_cast<MWidgetController *>(content);
    QString styleName;
    if (controller) {
        styleName = controller->styleName();
    }
    if (styleName.contains("InputField")) {
        titleLabel->setStyleName("CommonFieldLabel");
        Qt::LayoutDirection direction = MLocale::directionForText(title);
        Qt::Alignment alignment = direction == Qt::RightToLeft ? Qt::AlignTop | Qt::AlignRight
                                                               : Qt::AlignTop | Qt::AlignLeft;
        titleLabel->setAlignment(alignment);
    }
    if (styleName.contains("CommonSubTitle")) {
        titleLabel->setStyleName("CommonTitle");
    }
    if (styleName.startsWith("ButtonGroupContainer") || styleName.startsWith("CommonButtonGroup")
        || styleName.startsWith("CommonPanel") || !controller) {
        DividerHeader *header = new DividerHeader("");
        titleLabel->setStyleName("CommonGroupHeader");
        header->setLabel(titleLabel);
        return header;
    }
    return titleLabel;
}

void SimpleFrame::setContent(MWidget *content)
{
    d_ptr->content = content;
    createContent();
}

MWidget *SimpleFrame::content() const
{
    return d_ptr->content;
}

void SimpleFrame::createContent()
{
    MLayout *layout = new MLayout(this);
    setLayout(layout);
    layout->setContentsMargins(0, 0, 0, 0);
    MLinearLayoutPolicy *policy = new MLinearLayoutPolicy(layout, Qt::Vertical);
    if (!d_ptr->titleLabel && d_ptr->title != "") {
        policy->addItem(d_ptr->createTitle());
    }
    policy->addItem(d_ptr->content, Qt::AlignCenter);
}

SimpleFramePrivate::SimpleFramePrivate()
    : content(0),
      titleLabel(0)
{
}

SimpleFrame::~SimpleFrame()
{
    delete d_ptr;
}

}
