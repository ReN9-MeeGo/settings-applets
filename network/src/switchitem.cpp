#include "switchitem.h"

#include <MButton>
#include <MHelpButton>
#include <MLabel>
#include <QGraphicsGridLayout>

SwitchItem::SwitchItem(QGraphicsItem *parent) :
    MWidgetController(parent),
    m_layout(0)
{
    setStyleName("CommonLargePanelInverted");
    m_layout = new QGraphicsGridLayout(this);
    m_layout->setContentsMargins(0, 0, 0, 0);
    m_layout->setSpacing(0);

    m_title = new MLabel(this);
    m_title->setStyleName("CommonSingleTitleInverted");
    m_title->setAlignment(Qt::AlignLeft | Qt::AlignBottom);
    m_title->setTextElide(false);
    m_title->setWordWrap(true);
    m_title->setWrapMode(QTextOption::WordWrap);

    m_subtitle = new MLabel(this);
    m_subtitle->setStyleName("CommonSubTextInverted");
    m_subtitle->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    m_subtitle->setTextElide(false);
    m_subtitle->setWordWrap(true);
    m_subtitle->setWrapMode(QTextOption::WordWrap);

    m_button = new MButton(this);
    m_button->setVisible(false);
    m_button->setViewType(MButton::switchType);
    m_button->setCheckable(true);
    m_button->setObjectName("CommonSwitch");
    m_button->setStyleName("CommonRightSwitchInverted");

    m_layout->addItem(m_title, 0, 0, Qt::AlignLeft | Qt::AlignVCenter);
    m_layout->addItem(m_subtitle, 1, 0, Qt::AlignLeft | Qt::AlignVCenter);
    m_layout->addItem(m_button, 0, 2, 2, 1, Qt::AlignHCenter | Qt::AlignVCenter);
    m_layout->setColumnStretchFactor(0, 1);
    setLayout(m_layout);
}

void SwitchItem::setTitle(const QString &title)
{
    m_title->setText(title);
}

void SwitchItem::setSubtitle(const QString &subtitle)
{
    m_subtitle->setText(subtitle);
}

void SwitchItem::setHelpPageID(const QString &pageId)
{
    if (!pageId.isEmpty()) {
        if (m_helpButton) {
            m_helpButton->setVisible(true);
        } else {
            m_helpButton = new MHelpButton("", this);
            m_helpButton->setObjectName("helpButton");
            m_helpButton->setViewType(MButton::iconType);
            m_helpButton->setIconID("icon-s-description-inverse");
            m_layout->addItem(m_helpButton, 0, 1, 2, 1, Qt::AlignHCenter | Qt::AlignVCenter);
            m_helpButton->setVisible(false);
        }
        m_helpButton->setPageID(pageId);
    } else {
        delete m_helpButton;
    }
}

void SwitchItem::showButtons()
{
    m_button->setVisible(true);
    if (m_helpButton)
        m_helpButton->setVisible(true);
}

MButton *SwitchItem::button() const
{
    return m_button;
}
