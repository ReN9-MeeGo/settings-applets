#include "wepkeyseditwidget.h"
#include "wepkeytextedit.h"
#include <buttongroupcontainer.h>
#include <propertyeditormanager.h>
#include <MButton>
#include <MLabel>
#include <MLocale>
#include <QGraphicsLinearLayout>

namespace ConnUi {

class WepKeysEditWidgetPrivate
{
public:
    PropertyEditorManager *manager;
};

WepKeysEditWidget::WepKeysEditWidget(PropertyEditorManager *manager, MWidget *parent)
    : SimpleFrame(qtTrId("qtn_conn_wep_keys"), parent),
      d_ptr(new WepKeysEditWidgetPrivate)
{
    d_ptr->manager = manager;
    manager->setButtonGroupLimit(5);
    initWidget();
}

void WepKeysEditWidget::initWidget()
{
    MWidget *widget = new MWidget;
    QGraphicsLinearLayout *layout = new QGraphicsLinearLayout(Qt::Vertical);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    widget->setLayout(layout);

    MLocale locale;
    QStringList texts;
    texts << locale.formatNumber(1) << locale.formatNumber(2) << locale.formatNumber(3) << locale.formatNumber(4);
    QVariantList values;
    values << 1 << 2 << 3 << 4;

    MWidget *editor = d_ptr->manager->createEditor("wlan_wepdefkey", texts, values);
    ButtonGroupContainer *group = qobject_cast<ButtonGroupContainer *>(editor);
    if (group) {
        group->setFixedModeEnabled(true);
        group->setFixedModeOrientation(Qt::Horizontal);
        group->button(0)->setStyleName("CommonLeftSplitButton");
        group->button(1)->setStyleName("CommonHorizontalCenterSplitButton");
        group->button(2)->setStyleName("CommonHorizontalCenterSplitButton");
        group->button(3)->setStyleName("CommonRightSplitButton");
    }

    MLabel *label = new MLabel(qtTrId("qtn_conn_default_wep_key"));
    label->setStyleName("CommonGroupHeader");
    MWidgetController *header = new MWidgetController;
    header->setStyleName("CommonGroupHeaderPanel");
    QGraphicsLinearLayout *headerLayout = new QGraphicsLinearLayout(Qt::Horizontal, header);
    headerLayout->setContentsMargins(0, 0, 0, 0);
    headerLayout->setSpacing(0);
    headerLayout->addStretch(1);
    headerLayout->addItem(label);

    MWidget *defaultKey = new MWidget;
    QGraphicsLinearLayout *defaultKeyLayout = new QGraphicsLinearLayout(Qt::Vertical, defaultKey);
    defaultKeyLayout->setContentsMargins(0, 0, 0, 0);
    defaultKeyLayout->setSpacing(0);
    defaultKeyLayout->addItem(header);
    defaultKeyLayout->addItem(editor);
    layout->addItem(defaultKey);

    QStringList keys;
    keys << "wlan_wepkey1" << "wlan_wepkey2" << "wlan_wepkey3" << "wlan_wepkey4";
    for (int i = 0; i < keys.count(); ++i) {
        WepKeyTextEdit *edit = new WepKeyTextEdit;
        d_ptr->manager->bindEditor(edit, keys[i], QVariant::String);
        edit->setStyleName("CommonSingleInputFieldLabeled");
        edit->setObjectName(keys[i]);

        QString title = qtTrId("qtn_conn_wep_key_1_4").arg(locale.formatNumber(i + 1));
        SimpleFrame *frame = new SimpleFrame(title);
        frame->setContent(edit);
        layout->addItem(frame);
        MWidgetController *spacer = new MWidgetController;
        spacer->setStyleName("CommonLargeSpacer");
        layout->addItem(spacer);
    }

    setContent(widget);
}

WepKeysEditWidget::~WepKeysEditWidget()
{
    delete d_ptr;
    d_ptr = 0;
}

}
