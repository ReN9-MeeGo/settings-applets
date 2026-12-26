#include "operatoritem.h"

#include <MImageWidget>
#include <MLabel>
#include <MProgressIndicator>
#include <QGraphicsGridLayout>
#include <QImage>
#include <QTimer>
#include "debug.h"

OperatorItem::OperatorItem(QGraphicsItem *parent) :
    MListItem(parent),
    m_layout(0),
    m_title(0),
    m_icon(0),
    m_spinner(0),
    m_spinning(false)
{
    setStyleName("CommonPanelInverted");
    setLayout(createLayout());
}

OperatorItem::~OperatorItem()
{
    delete m_icon;
    delete m_spinner;
}

QGraphicsGridLayout *OperatorItem::createLayout()
{
    if (!m_layout) {
        m_layout = new QGraphicsGridLayout(this);
        m_layout->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        m_layout->setContentsMargins(0, 0, 0, 0);
        m_layout->setSpacing(0);
        m_layout->addItem(titleWidget(), 0, 0, Qt::AlignLeft | Qt::AlignVCenter);
        m_layout->addItem(iconWidget(), 0, 1, Qt::AlignLeft | Qt::AlignVCenter);
    }
    return m_layout;
}

MLabel *OperatorItem::titleWidget()
{
    if (!m_title) {
        m_title = new MLabel(this);
        m_title->setStyleName("CommonSingleTitleInverted");
        m_title->setTextElide(true);
    }
    return m_title;
}

MImageWidget *OperatorItem::iconWidget()
{
    if (!m_icon) {
        m_icon = new MImageWidget();
        m_icon->setStyleName("CommonRightIcon");
    }
    return m_icon;
}

QString OperatorItem::title()
{
    if (m_title)
        return m_title->text();
    return "";
}

void OperatorItem::setTitle(const QString &title)
{
    titleWidget()->setText(title);
}

QString OperatorItem::iconId()
{
    if (m_icon)
        return m_icon->imageId();
    return "";
}

void OperatorItem::setIconId(const QString &iconId)
{
    TRACE;
    if (iconId.isEmpty())
        iconWidget()->setImage(QImage());
    else
        iconWidget()->setImage(iconId);
}

void OperatorItem::setSpinner(const bool &on)
{
    TRACE << on;
    if (m_spinning == on)
        return;
    m_spinning = on;
    if (on) {
        if (!m_spinner) {
            m_spinner = new MProgressIndicator(0, MProgressIndicator::spinnerType);
            m_spinner->setStyleName("CommonListItemSpinnerInverted");
        }
        m_spinner->setVisible(false);
        removeFromLayout(iconWidget());
        iconWidget()->setVisible(false);
        m_layout->addItem(m_spinner, 0, 1, Qt::AlignHCenter | Qt::AlignVCenter);
        QTimer::singleShot(25, this, SLOT(showSpinner()));
    } else {
        removeFromLayout(m_spinner);
        delete m_spinner;
        m_spinner = 0;
        iconWidget()->setVisible(false);
        m_layout->addItem(m_icon, 0, 1, Qt::AlignHCenter | Qt::AlignVCenter);
        QTimer::singleShot(25, this, SLOT(showIcon()));
    }
}

void OperatorItem::showSpinner()
{
    if (m_spinner) {
        m_spinner->setVisible(true);
        m_spinner->setUnknownDuration(true);
        if (m_icon)
            m_icon->setVisible(false);
    }
}

void OperatorItem::showIcon()
{
    if (m_icon) {
        m_icon->setVisible(true);
        if (m_spinner)
            m_spinner->setVisible(false);
    }
}

bool OperatorItem::removeFromLayout(QGraphicsLayoutItem *item)
{
    if (item) {
        for (int i = 0; i < m_layout->count(); ++i) {
            if (item == m_layout->itemAt(i)) {
                m_layout->removeAt(i);
                return true;
            }
        }
    }
    return false;
}
