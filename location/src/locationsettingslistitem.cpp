#include "locationsettingslistitem.h"

#include <MLabel>
#include <MLayout>
#include <MLinearLayoutPolicy>

LocationSettingsListItem::LocationSettingsListItem(QGraphicsItem *parent)
    : MStylableWidget(parent)
{
    m_titleLabel = new MLabel("titleLabelWidget", this);
    m_subtitleLabel = new MLabel("subTitleLabelWidget", this);
    titleLabelWidget()->setStyleName("CommonTitleInverted");
    subtitleLabelWidget()->setStyleName("CommonSubTextInverted");
    createLayout();
    setLayout(m_layout);
}

LocationSettingsListItem::~LocationSettingsListItem()
{
    clearLayout();
}

void LocationSettingsListItem::createLayout()
{
    m_layout = new MLayout;
    m_portraitPolicy = new MLinearLayoutPolicy(m_layout, Qt::Vertical);
    m_landscapePolicy = new MLinearLayoutPolicy(m_layout, Qt::Vertical);

    m_portraitPolicy->insertItem(0, m_titleLabel);
    m_portraitPolicy->insertItem(1, m_subtitleLabel);
    m_landscapePolicy->insertItem(0, m_titleLabel);
    m_landscapePolicy->insertItem(1, m_subtitleLabel);

    m_layout->setLandscapePolicy(m_landscapePolicy);
    m_layout->setPortraitPolicy(m_portraitPolicy);

    m_portraitPolicy->setContentsMargins(0, 0, 0, 0);
    m_landscapePolicy->setContentsMargins(0, 0, 0, 0);
    m_portraitPolicy->setSpacing(0);
    m_landscapePolicy->setSpacing(0);
}

QString LocationSettingsListItem::title()
{
    return m_titleLabel->text();
}

QString LocationSettingsListItem::subtitle()
{
    return m_subtitleLabel->text();
}

void LocationSettingsListItem::setTitle(QString title)
{
    m_titleLabel->setText(title);
}

void LocationSettingsListItem::setSubtitle(QString subtitle)
{
    m_subtitleLabel->setText(subtitle);
}

MLabel *LocationSettingsListItem::subtitleLabelWidget()
{
    return m_subtitleLabel;
}

MLabel *LocationSettingsListItem::titleLabelWidget()
{
    return m_titleLabel;
}

void LocationSettingsListItem::clearLayout()
{
}
