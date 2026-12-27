#include "forwardingcontainer.h"

#include <MApplication>
#include <MLayout>
#include <MLinearLayoutPolicy>
#include <MLocale>
#include <QContact>
#include <QContactFetchHint>
#include <QContactManager>
#include <QContactPhoneNumber>
#include <QHashIterator>
#include "contactpicker.h"
#include "dcpcall.h"
#include "debug.h"




void ForwardingContainer::sheetAccepted()
{
    TRACE;
    ForwardingItem *item = 0;
    if (m_items.contains(m_sheet->divertType()))
        item = m_items[m_sheet->divertType()];
    if (item)
        handleNumberSheetInput(m_sheet->number(), item, m_sheet->divertType());
    delete m_sheet;
    m_sheet = 0;
}

void ForwardingContainer::widgetToggled(bool toggle)
{
    ForwardingItem *item = static_cast<ForwardingItem *>(sender());
    CellularAction::DivertType type = m_items.key(item);
    TRACE << toggle << type;
    if (!toggle) {
        item->showSpinner(true);
        emit itemDeactivated(type);
    } else {
        launchNumberSheet(item, item->numberContentItemText());
    }
    if (type == CellularAction::Unconditional) {
        if (!toggle)
            updateConditionalUi();
        hideConditionalItems(toggle);
    }
}

ForwardingContainer::ForwardingContainer(MWidget *parent) :
    MWidgetController(parent),
    m_policy(0),
#ifndef NON_MATCHING
    m_sheet(0)
#else
    m_sheet(0),
    m_currentItem(0)
#endif
{
    setStyleName("CommonContainerInverted");
    setObjectName("ForwardingContainer");
    TRACE;
    setSizePolicy(sizePolicy().horizontalPolicy(), QSizePolicy::Fixed);
    MLayout *layout = new MLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    m_policy = new MLinearLayoutPolicy(layout, Qt::Vertical);
    m_policy->setSpacing(0);
    m_order.append(CellularAction::Unconditional);
    m_order.append(CellularAction::Busy);
    m_order.append(CellularAction::NoReply);
    m_order.append(CellularAction::NotReachable);
}

void ForwardingContainer::updateConditionalUi()
{
    TRACE;
    QHashIterator<CellularAction::DivertType, ForwardingItem *> i(m_items);
    while (i.hasNext()) {
        i.next();
        if (i.key() != CellularAction::Unconditional) {
            addDivertToUpdateList(i.key());
            i.value()->showSpinner(true);
        }
    }
}

void ForwardingContainer::updateUnconditionalUi()
{
    TRACE;
    addDivertToUpdateList(CellularAction::Unconditional);
    if (m_items.contains(CellularAction::Unconditional)) {
        ForwardingItem *item = m_items[CellularAction::Unconditional];
        if (item)
            item->showSpinner(true);
    }
}

ForwardingContainer::~ForwardingContainer()
{
    TRACE;
    delete m_sheet;
}

void ForwardingContainer::updateItem(CellularAction::DivertType type, bool active, const QString &number, int delay, bool keepNumber)
{
    TRACE << type << active << number << delay;
    if (!m_items.contains(type)) {
        TRACE << "invalid item";
        return;
    }
    ForwardingItem *item = m_items[type];
    item->showSpinner(false);
    if (type == CellularAction::Unconditional) {
        hideItem(false, item);
        if (!active) {
            hideConditionalItems(false);
            checkConditionalDiverts();
        }
    } else {
        hideItem(itemToggleState(CellularAction::Unconditional), item);
    }
    if (keepNumber)
        item->update(active, item->numberContentItemText());
    else
        item->update(active, number);
    removeDivertFromUpdateList(type);
    if (type == CellularAction::NoReply && active && delay > 0)
        item->setDelay(delay);
}

void ForwardingContainer::clearItems()
{
    TRACE;
    QHashIterator<CellularAction::DivertType, ForwardingItem *> i(m_items);
    while (i.hasNext()) {
        i.next();
        removeItem(i.key());
    }
}

void ForwardingContainer::handleNumberSheetInput(const QString &number, ForwardingItem *item, CellularAction::DivertType type)
{
    TRACE << number;
    if (!item) {
        TRACE << "NULL widget provided for the handler. Aborting.";
        return;
    }
    switch (item->lastAction()) {
    case ForwardingItem::NumberClicked:
        if (number.isEmpty()) {
            item->showSpinner(true);
            emit itemDeactivated(type);
        } else if (number.compare(item->numberContentItemText()) != 0) {
            item->showSpinner(true);
            emit itemActivated(type, number, item->delay());
        }
        break;
    case ForwardingItem::SwitchedOn:
        if (!number.isEmpty()) {
            item->showSpinner(true);
            emit itemActivated(type, number, item->delay());
        } else {
            item->update(false, "");
            hideConditionalItems(false);
        }
        break;
    default:
        break;
    }
}

void ForwardingContainer::sheetRejected()
{
    TRACE;
    if (m_items.contains(m_sheet->divertType())) {
        ForwardingItem *item = m_items[m_sheet->divertType()];
        if (item && item->lastAction() == ForwardingItem::SwitchedOn) {
            item->update(false, "");
            hideConditionalItems(false);
        }
    }
    delete m_sheet;
    m_sheet = 0;
}

void ForwardingContainer::ppDetailDisappear(int result)
{
    TRACE << result;
    if (result == M::CancelButton)
        launchNumberSheet(m_currentItem);
}

void ForwardingContainer::hideConditionalItems(bool hide)
{
    QHashIterator<CellularAction::DivertType, ForwardingItem *> i(m_items);
    while (i.hasNext()) {
        i.next();
        if (i.key() != CellularAction::Unconditional) {
            hideItem(hide, i.value());
            m_updateList.removeAt(m_updateList.indexOf(i.key()));
        }
    }
}

void ForwardingContainer::createItems()
{
    TRACE;
    ForwardingItem *item = new ForwardingItem(this);
    m_items[CellularAction::Unconditional] = item;
    hideItem(false, item);
    m_items[CellularAction::NoReply] = item = new ForwardingItem(this);
    item->setDelay(20);
    item = new ForwardingItem(this);
    m_items[CellularAction::Busy] = item;
    item = new ForwardingItem(this);
    m_items[CellularAction::NotReachable] = item;

    QHashIterator<CellularAction::DivertType, ForwardingItem *> i(m_items);
    while (i.hasNext()) {
        i.next();
        item = i.value();
        item->setObjectName(QString("ForwardingItem_%1").arg(i.key()));
        connect(item, SIGNAL(widgetToggled(bool)), this, SLOT(widgetToggled(bool)));
        connect(item, SIGNAL(numberContentItemClicked()), this, SLOT(launchNumberSheet()));
        if (i.key() != CellularAction::Unconditional)
            item->setVisible(false);
    }
    retranslateUi();
}

void ForwardingContainer::removeDivertFromUpdateList(CellularAction::DivertType type)
{
    TRACE << m_updateList.count() << type;
    m_updateList.removeAt(m_updateList.indexOf(type));
    if (!m_updateList.isEmpty() && !m_updateList.contains(CellularAction::Unconditional) && !itemToggleState(CellularAction::Unconditional))
        return;
    if (m_updateList.isEmpty() || (!m_updateList.contains(CellularAction::Unconditional) && itemToggleState(CellularAction::Unconditional))) {
        if (m_items.isEmpty() && m_updateList.isEmpty()) {
            TRACE << "emit initFailed()";
            emit initFailed();
        }
    }
}

void ForwardingContainer::hideItem(bool hide, ForwardingItem *item)
{
    TRACE << m_items.key(item) << hide;
    if (hide) {
        m_policy->removeItem(item);
        item->showSpinner(false);
    } else if (m_policy->indexOf(item) < 0) {
        m_policy->insertItem(m_order.indexOf(m_items.key(item)), item);
    }
    item->setVisible(!hide);
}

void ForwardingContainer::ppDone(QList<QContactId> a)
{
    TRACE << a;
    if (a.isEmpty()) {
        launchNumberSheet(m_currentItem);
    } else {
        QContactManager manager;
        QContact contact = manager.contact(a.at(0).localId());
        QList<QContactDetail> details = contact.details(QContactPhoneNumber::FieldNumber);
        if (details.count() > 1) {
            ContactDetailSelector *selector = new ContactDetailSelector(contact, details, ContactDetailSelector::SingleSelection);
            connect(selector, SIGNAL(detailsSelected(const QList<QContactDetail> &)),
                    this, SLOT(ppDetailDone(const QList<QContactDetail>&)));
            connect(selector, SIGNAL(finished(int)), this, SLOT(ppDetailDisappear(int)));
            selector->appear(MApplication::instance()->activeWindow(), MSceneWindow::DestroyWhenDone);
        } else {
            ppDetailDone(details);
        }
    }
}

void ForwardingContainer::checkUnconditionalDivert()
{
    TRACE;
    updateUnconditionalUi();
    emit checkUnconditionalDivertState();
}

void ForwardingContainer::removeItem(CellularAction::DivertType type)
{
    TRACE << type;
    if (m_items.contains(type)) {
        ForwardingItem *item = m_items[type];
        hideItem(true, item);
        m_items.remove(type);
        delete item;
    }
    removeDivertFromUpdateList(type);
}

void ForwardingContainer::ppDetailDone(const QList<QContactDetail> &details)
{
    TRACE << details;
    if (details.isEmpty()) {
        launchNumberSheet(m_currentItem);
    } else {
        QContactDetail detail = details.first();
        TRACE << detail;
        TRACE << detail.value(detail.definitionName());
        launchNumberSheet(m_currentItem, detail.value(detail.definitionName()));
    }
}

void ForwardingContainer::retranslateUi()
{
    TRACE;
    if (m_items.contains(CellularAction::Unconditional))
        m_items[CellularAction::Unconditional]->setLabel(qtTrId(DcpCall::ForwUnconditional));
    if (m_items.contains(CellularAction::Busy))
        m_items[CellularAction::Busy]->setLabel(qtTrId(DcpCall::ForwBusy));
    if (m_items.contains(CellularAction::NoReply))
        m_items[CellularAction::NoReply]->setLabel(qtTrId(DcpCall::ForwNoReply));
    if (m_items.contains(CellularAction::NotReachable))
        m_items[CellularAction::NotReachable]->setLabel(qtTrId(DcpCall::ForwNotReachable));
}

bool ForwardingContainer::itemToggleState(CellularAction::DivertType type)
{
    if (m_items.contains(type))
        return m_items[type]->switchState();
    return false;
}

void ForwardingContainer::launchNumberSheet(ForwardingItem *item, QString number)
{
    TRACE << number;
    if (!m_sheet) {
        if (!item)
            item = static_cast<ForwardingItem *>(sender());
        if (number.isEmpty())
            number = item->numberContentItemText();
        m_currentItem = item;
        CellularAction::DivertType type = m_items.key(item);
        MLocale locale;
        m_sheet = new ForwardingSheet(locale.toLocalizedNumbers(number), type);
        connect(m_sheet, SIGNAL(accepted()), this, SLOT(sheetAccepted()));
        connect(m_sheet, SIGNAL(accepted()), m_sheet, SLOT(disappear()));
        connect(m_sheet, SIGNAL(rejected()), this, SLOT(sheetRejected()));
        connect(m_sheet, SIGNAL(rejected()), m_sheet, SLOT(disappear()));
        connect(m_sheet, SIGNAL(launchContentPicker()), this, SLOT(launchContentPicker()));
        m_sheet->appear();
    }
}

void ForwardingContainer::launchContentPicker()
{
    TRACE;
    ContactsGui::openContactPicker(this, SLOT(ppDone(QList<QContactId>)), true, ContactsPickerFilter::FilterFlag2);
    delete m_sheet;
    m_sheet = 0;
}

void ForwardingContainer::addDivertToUpdateList(CellularAction::DivertType type)
{
    TRACE << type;
    if (!m_updateList.contains(type))
        m_updateList.append(type);
}

void ForwardingContainer::clearDivertNumber(CellularAction::DivertType type)
{
    TRACE;
    if (m_items.contains(type))
        m_items[type]->clearNumberContentItemText();
}

void ForwardingContainer::checkConditionalDiverts()
{
    TRACE;
    updateConditionalUi();
    emit checkConditionalDivertStates();
}
