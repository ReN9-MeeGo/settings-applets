#include "drilldownitem.h"
#include <MImageWidget>
#include <MLabel>
#include <MStylableWidget>
#include <QGraphicsGridLayout>

DrillDownItem::DrillDownItem(IconType iconType, bool multiLine, QGraphicsItem *parent)
    : MListItem(parent),
      m_layout(0),
      m_iconType(iconType),
      m_multiLine(multiLine)
{
    createLayout();
    setStyleName(QLatin1String(m_multiLine ? "CommonLargePanelInverted" : "CommonPanelInverted"));
}

void DrillDownItem::createLayout()
{
    m_layout = new QGraphicsGridLayout(this);
    m_layout->setContentsMargins(0, 0, 0, 0);
    m_layout->setSpacing(0);
    m_layout->addItem(titleLabelWidget(), 0, 0, 1, 2, Qt::AlignLeft | Qt::AlignTop);
    m_layout->addItem(imageWidget(), 0, 2, 3, 1, Qt::AlignVCenter | Qt::AlignRight);
    m_layout->addItem(subtitleLabelWidget(), 1, 0, 1, 2, Qt::AlignLeft | Qt::AlignTop);
    QGraphicsWidget *spacer;
    if (m_multiLine) {
        MStylableWidget *widget = new MStylableWidget();
        widget->setStyleName(QLatin1String("CommonSmallSpacer"));
        spacer = widget;
    } else {
        spacer = createSpacer();
    }
    m_layout->addItem(spacer, 2, 0, 1, 2);
}

MImageWidget *DrillDownItem::imageWidget()
{
    if (!m_image) {
        m_image = new MImageWidget(this);
        m_image->setStyleName(QLatin1String("CommonDrillDownIcon"));
        if (m_iconType == DrillDownIcon)
            m_image->setImage(QLatin1String("icon-m-common-drilldown-arrow-inverse"));
        else
            m_image->setImage(QLatin1String("icon-m-textinput-combobox-arrow"));
    }
    return m_image;
}

void DrillDownItem::setTitle(const QString &title)
{
    titleLabelWidget()->setText(title);
}

MLabel *DrillDownItem::titleLabelWidget()
{
    if (!m_title) {
        m_title = new MLabel(this);
        m_title->setStyleName(QLatin1String("CommonTitleInverted"));
        m_title->setObjectName(QLatin1String("titleLabel"));
    }
    return m_title;
}

void DrillDownItem::setSubtitle(const QString &subtitle)
{
    subtitleLabelWidget()->setText(subtitle);
}

MLabel *DrillDownItem::subtitleLabelWidget()
{
    if (!m_subtitle) {
        m_subtitle = new MLabel(this);
        m_subtitle->setStyleName(QLatin1String("CommonSubTitleInverted"));
        m_subtitle->setObjectName(QLatin1String("subtitleLabel"));
        if (m_multiLine) {
            m_subtitle->setWordWrap(true);
            m_subtitle->setWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);
        } else {
            m_subtitle->setTextElide(true);
        }
    }
    return m_subtitle;
}

DrillDownItem::~DrillDownItem()
{
}

QGraphicsWidget *DrillDownItem::createSpacer()
{
    QGraphicsWidget *spacer = new QGraphicsWidget(this);
    spacer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    return spacer;
}
