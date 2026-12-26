#include "datetimepanelview.h"

#include <MButton>
#include <MGridLayoutPolicy>
#include <MLayout>
#include <MLocale>
#include <MViewCreator>
#include "datetimepanel.h"

M_REGISTER_VIEW_NEW(DateTimePanelView, DateTimePanel)

class DateTimePanelViewPrivate
{
public:
    DateTimePanelViewPrivate(DateTimePanelView *q, DateTimePanel *controller);
    ~DateTimePanelViewPrivate();
    void updateDateTime();

    DateTimePanel *controller;    // 0x0
    MLayout *layout;              // 0x4
    MGridLayoutPolicy *policy;    // 0x8
    MButton *button;              // 0xc

private:
    Q_DECLARE_PUBLIC(DateTimePanelView)

    DateTimePanelView *q_ptr;     // 0x10
};

void DateTimePanelView::setupModel()
{
    MWidgetView::setupModel();
    Q_D(DateTimePanelView);
    if (!model()->timeStyle().isEmpty())
        d->button->setStyleName(model()->timeStyle());
    d->updateDateTime();
    update();
}

DateTimePanelViewPrivate::~DateTimePanelViewPrivate()
{
}

DateTimePanelView::~DateTimePanelView()
{
    delete d_ptr;
    d_ptr = 0;
}

void DateTimePanelView::updateData(const QList<const char*> &modifications)
{
    MWidgetView::updateData(modifications);
    Q_D(DateTimePanelView);
    foreach (const char *member, modifications) {
        if (member == DateTimePanelModel::DateTime || member == DateTimePanelModel::IcuCustomDateFormat
            || member == DateTimePanelModel::CustomDateFormat)
            d->updateDateTime();
        else if (member == DateTimePanelModel::TimeStyle)
            d->button->setStyleName(model()->timeStyle());
    }
    update();
}

DateTimePanelViewPrivate::DateTimePanelViewPrivate(DateTimePanelView *q, DateTimePanel *controller) :
    controller(controller),
    layout(new MLayout(controller)),
    policy(new MGridLayoutPolicy(layout)),
    button(new MButton(controller)),
    q_ptr(q)
{
    button->setStyleName("DateTimeButton");
    policy->setContentsMargins(0, 0, 0, 0);
    policy->setSpacing(0);
    policy->addItem(button, 0, 0, 1, 1, Qt::AlignCenter);
    layout->setPolicy(policy);
    controller->setLayout(layout);
    QObject::connect(button, SIGNAL(clicked()), controller, SIGNAL(clicked()));
}

void DateTimePanelView::updateDateTime()
{
    Q_D(DateTimePanelView);
    d->updateDateTime();
}

DateTimePanelView::DateTimePanelView(DateTimePanel *controller) :
    MWidgetView(),
    d_ptr(new DateTimePanelViewPrivate(this, controller))
{
    Q_D(DateTimePanelView);
    connect(d->controller, SIGNAL(localeUpdated()), this, SLOT(updateDateTime()));
}

void DateTimePanelViewPrivate::updateDateTime()
{
    Q_Q(DateTimePanelView);
    MLocale *locale = q->model()->locale();
    QString format = q->model()->customDateFormat();
    bool icu = q->model()->icuCustomDateFormat();
    if (format.isEmpty()) {
        format = locale->icuFormatString(q->model()->dateFormat(), q->model()->timeFormat());
        icu = true;
    }
    QString text;
    if (icu)
        text = locale->formatDateTimeICU(q->model()->dateTime(), format);
    else
        text = locale->formatDateTime(q->model()->dateTime(), format);
    button->setText(text);
}
