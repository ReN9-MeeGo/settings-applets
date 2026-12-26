#include "forwardingsheet.h"

#include <MBasicSheetHeader>
#include <MButton>
#include <MGridLayoutPolicy>
#include <MInputMethodState>
#include <MLabel>
#include <MLayout>
#include <MLocale>
#include <MTextEdit>
#include <QAction>
#include <QStringList>
#include <QVariant>
#include "dcpcall.h"
#include "debug.h"


QString ForwardingSheet::number()
{
    TRACE;
    return m_number;
}

ForwardingSheet::~ForwardingSheet()
{
    TRACE;
}

ForwardingSheet::ForwardingSheet(const QString &number, CellularAction::DivertType type) :
    MSheet(),
    m_edit(0),
    m_number(number),
    m_type(type)
{
    setStyleName("Inverted");
    setLayout();
}

CellularAction::DivertType ForwardingSheet::divertType()
{
    TRACE;
    return m_type;
}

void ForwardingSheet::setLayout()
{
    TRACE;
    MLayout *layout = new MLayout(0);
    layout->setContentsMargins(0, 0, 0, 0);
    MGridLayoutPolicy *policy = new MGridLayoutPolicy(layout);
    policy->setContentsMargins(0, 0, 0, 0);
    policy->setSpacing(0);

    MLabel *title = new MLabel(qtTrId(DcpCall::EnterOrSelectNumber), this);
    title->setWrapMode(QTextOption::WordWrap);
    title->setWordWrap(true);
    title->setStyleName("CommonHeaderInverted");
    policy->addItem(title, 0, 0, 1, 2);

    MLabel *label = new MLabel(qtTrId(DcpCall::PhoneNumberText), this);
    label->setStyleName("CommonFieldLabelInverted");
    MLocale locale;
    QStringList scripts = locale.localeScripts();
    if (scripts[0] == "Arab" || scripts[0] == "Hebr")
        label->setAlignment(Qt::AlignRight);
    policy->addItem(label, 1, 0, 1, 1);

    m_edit = new MTextEdit(MTextEditModel::SingleLine, m_number, this);
    m_edit->setStyleName("CommonSingleInputFieldLabeledInverted");
    policy->addItem(m_edit, 2, 0, 1, 1);
    m_edit->setContentType(M::PhoneNumberContentType);

    MButton *button = new MButton(this);
    button->setObjectName("celluiAddContactButton");
    button->setStyleName("CommonRightInputFieldButton");
    button->setIconID("icon-m-telephony-add-contact");
    policy->addItem(button, 2, 1, 1, 1, Qt::AlignCenter);
    policy->setRowStretchFactor(3, 1);

    QGraphicsWidget *widget = new QGraphicsWidget(this);
    widget->setLayout(layout);
    setCentralWidget(widget);

    MBasicSheetHeader *header = new MBasicSheetHeader(this);
    header->setStyleName("Inverted");
    header->setPositiveAction(new QAction(qtTrId(DcpCall::SaveText), header));
    header->setNegativeAction(new QAction(qtTrId(DcpCall::CancelText), header));
    setHeaderWidget(header);

    connect(header->positiveAction(), SIGNAL(triggered()), this, SIGNAL(accepted()));
    connect(header->negativeAction(), SIGNAL(triggered()), this, SIGNAL(rejected()));
    connect(button, SIGNAL(clicked()), this, SIGNAL(launchContentPicker()));
    connect(m_edit, SIGNAL(textChanged()), this, SLOT(numberChanged()));
    connect(m_edit, SIGNAL(returnPressed()), this, SIGNAL(accepted()));

    m_attributes = MInputMethodState::instance()->registerAttributeExtension();
    m_edit->attachToolbar(m_attributes);
    MInputMethodState::instance()->setExtendedAttribute(m_attributes, "/keys", "actionKey", "icon", "");
    MInputMethodState::instance()->setExtendedAttribute(m_attributes, "/keys", "actionKey", "label", qtTrId(DcpCall::SaveText));
    MInputMethodState::instance()->setExtendedAttribute(m_attributes, "/keys", "actionKey", "highlighted", true);
    numberChanged();
    connect(this, SIGNAL(appearing()), this, SLOT(focusEdit()));
}

void ForwardingSheet::numberChanged()
{
    TRACE;
    m_number = m_edit ? m_edit->text() : "";
    bool enabled = !m_number.isEmpty();
    MInputMethodState::instance()->setExtendedAttribute(m_attributes, "/keys", "actionKey", "enabled", enabled);
    MBasicSheetHeader *header = qobject_cast<MBasicSheetHeader *>(headerWidget());
    if (header)
        header->positiveAction()->setEnabled(enabled);
}

void ForwardingSheet::focusEdit()
{
    TRACE;
    m_edit->setFocus();
}
