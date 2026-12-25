#include "settingsitem.h"

#include <MButton>
#include <MHelpButton>
#include <MImageWidget>
#include <MLabel>
#include <MProgressIndicator>
#include <QGraphicsGridLayout>
#include <QGraphicsLinearLayout>
#include <QTimer>
#include "debug.h"

bool SettingsItem::isSpinning()
{
    TRACE << (m_spinner ? m_spinner->unknownDuration() : false);
    return m_spinner ? m_spinner->unknownDuration() : false;
}

QGraphicsLinearLayout *SettingsItem::helpPlaceHolder()
{
    if (!m_helpPlaceHolder) {
        QGraphicsLinearLayout *layout = new QGraphicsLinearLayout();
        layout->setContentsMargins(0, 0, 0, 0);
        layout->setSpacing(0);
        m_helpPlaceHolder = layout;
    }
    return m_helpPlaceHolder;
}

void SettingsItem::setSpinner(bool on)
{
    TRACE << on;
    setTitleStretchFactor(0);
    if (on) {
        if (!m_spinner) {
            m_spinner = new MProgressIndicator(this, MProgressIndicator::spinnerType);
            m_spinner->setVisible(false);
            m_spinner->setStyleName("CommonListItemSpinnerInverted");
        }
        if (spinnerPlaceHolder()->count() > 0) {
            if (spinnerPlaceHolder()->itemAt(0) != m_spinner) {
                spinnerPlaceHolder()->removeAt(0);
                spinnerPlaceHolder()->addItem(m_spinner);
            }
        } else {
            spinnerPlaceHolder()->addItem(m_spinner);
        }
        QTimer::singleShot(25, this, SLOT(startSpinning()));
    } else {
        spinnerPlaceHolder()->removeItem(m_spinner);
        if (hasSwitch()) {
            if (spinnerPlaceHolder()->count() > 0) {
                if (spinnerPlaceHolder()->itemAt(0) != button()) {
                    spinnerPlaceHolder()->removeAt(0);
                    spinnerPlaceHolder()->addItem(button());
                }
            } else {
                spinnerPlaceHolder()->addItem(button());
            }
        }
        deleteSpinner();
    }
    if (hasSwitch()) {
        if (!on)
            QTimer::singleShot(25, this, SLOT(showButton()));
        else if (m_button)
            m_button->setVisible(false);
    }
    setTitleStretchFactor(1);
}

SettingsItem::SettingsItem(SettingsItem::ItemStyle style, QGraphicsItem *parent) :
    MWidgetController(parent),
    m_style(style),
    m_titleLabel(0),
    m_subtitleLabel(0),
    m_image(0),
    m_button(0),
    m_spinner(0),
    m_spinnerPlaceHolder(0),
    m_infoButton(0),
    m_helpPlaceHolder(0)
{
    setStyleName("CommonPanelInverted");
    setLayout(createLayout());
}

QGraphicsLayout *SettingsItem::createLayout()
{
    QGraphicsGridLayout *layout = new QGraphicsGridLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    switch (itemStyle()) {
    case TitleWithSubtitle:
    case IconWithTitleAndSubtitle:
    case SwitchWithTitleAndSubtitle:
    case IconSwitchWithTitleAndSubtitle:
        titleLabelWidget()->setStyleName("CommonTitleInverted");
        subtitleLabelWidget()->setStyleName("CommonSubTitleInverted");
        subtitleLabelWidget()->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
        layout->addItem(titleLabelWidget(), 0, 0, Qt::AlignLeft | Qt::AlignVCenter);
        layout->addItem(subtitleLabelWidget(), 1, 0, Qt::AlignLeft | Qt::AlignVCenter);
        break;
    default:
        titleLabelWidget()->setStyleName("CommonSingleTitleInverted");
        layout->addItem(titleLabelWidget(), 0, 0, Qt::AlignLeft | Qt::AlignVCenter);
        break;
    }
    layout->addItem(helpPlaceHolder(), 0, 1, 2, 1, Qt::AlignCenter);
    if (hasIcon())
        layout->addItem(imageWidget(), 0, 2, 2, 1, Qt::AlignCenter);
    titleLabelWidget()->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    layout->addItem(spinnerPlaceHolder(), 0, layout->count(),
                    itemStyle() == SwitchWithTitleAndSubtitle ? 2 : 1, 1, Qt::AlignCenter);
    if (hasSwitch())
        spinnerPlaceHolder()->addItem(button());
    layout->setColumnStretchFactor(0, 1);
    return layout;
}

void SettingsItem::showButton()
{
    if (m_button)
        button()->setVisible(true);
}

MButton *SettingsItem::button()
{
    if (!m_button) {
        m_button = new MButton(this);
        m_button->setVisible(false);
        m_button->setViewType(MButton::switchType);
        m_button->setCheckable(true);
        m_button->setObjectName("CommonSwitch");
        m_button->setStyleName("CommonRightSwitchInverted");
    }
    return m_button;
}

MHelpButton *SettingsItem::infoButton()
{
    if (!m_infoButton) {
        m_infoButton = new MHelpButton("", this);
        m_infoButton->setObjectName("helpButton");
        m_infoButton->setViewType(MButton::iconType);
        m_infoButton->setIconID("icon-s-description-inverse");
        helpPlaceHolder()->addItem(m_infoButton);
        m_infoButton->setVisible(true);
    }
    return m_infoButton;
}

void SettingsItem::setTitle(const QString &title)
{
    titleLabelWidget()->setText(title);
}

void SettingsItem::wrapSingleTitle()
{
    if ((itemStyle() == SingleTitle || itemStyle() == SwitchWithTitle
         || itemStyle() == IconWithTitle || itemStyle() == IconSwitchWithTitle)
        && !titleLabelWidget()->wordWrap()) {
        titleLabelWidget()->setStyleName("CommonTitleInverted");
        titleLabelWidget()->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        titleLabelWidget()->setWordWrap(true);
        titleLabelWidget()->setWrapMode(QTextOption::WordWrap);
    }
}

MLabel *SettingsItem::titleLabelWidget()
{
    if (!m_titleLabel) {
        m_titleLabel = new MLabel(this);
        m_titleLabel->setTextElide(true);
        m_titleLabel->setObjectName("CommonTitle");
    }
    return m_titleLabel;
}

void SettingsItem::setSubtitle(const QString &subtitle)
{
    subtitleLabelWidget()->setText(subtitle);
}

MLabel *SettingsItem::subtitleLabelWidget()
{
    if (!m_subtitleLabel) {
        m_subtitleLabel = new MLabel(this);
        m_subtitleLabel->setTextElide(true);
        m_subtitleLabel->setObjectName("CommonSubTitle");
    }
    return m_subtitleLabel;
}

MImageWidget *SettingsItem::imageWidget()
{
    if (!m_image) {
        m_image = new MImageWidget(this);
        m_image->setObjectName("CommonMainIcon");
        if (hasSwitch())
            m_image->setStyleName("CommonSwitchIconInverted");
        else
            m_image->setStyleName("CommonRightIconInverted");
    }
    return m_image;
}

QString SettingsItem::title()
{
    return m_titleLabel ? m_titleLabel->text() : "";
}

QString SettingsItem::subtitle()
{
    return m_subtitleLabel ? m_subtitleLabel->text() : "";
}

QGraphicsLinearLayout *SettingsItem::spinnerPlaceHolder()
{
    if (!m_spinnerPlaceHolder) {
        QGraphicsLinearLayout *layout = new QGraphicsLinearLayout();
        layout->setContentsMargins(0, 0, 0, 0);
        layout->setSpacing(0);
        m_spinnerPlaceHolder = layout;
    }
    return m_spinnerPlaceHolder;
}

SettingsItem::~SettingsItem()
{
    delete m_titleLabel;
    delete m_subtitleLabel;
    delete m_button;
    delete m_spinner;
    delete m_spinnerPlaceHolder;
    delete m_infoButton;
    delete m_helpPlaceHolder;
}

void SettingsItem::setImageWidget(MImageWidget *imageWidget)
{
    if (!hasIcon())
        return;
    QGraphicsGridLayout *grid = static_cast<QGraphicsGridLayout *>(layout());
    if (m_image) {
        if (grid) {
            for (int i = 0; i < grid->count(); ++i) {
                if (grid->itemAt(i) == m_image) {
                    grid->removeAt(i);
                    break;
                }
            }
        }
        delete m_image;
        m_image = 0;
    }
    if (imageWidget) {
        m_image = imageWidget;
        if (grid)
            grid->addItem(m_image, 0, 2, 2, 1, Qt::AlignCenter);
    }
}

void SettingsItem::startSpinning()
{
    if (m_spinner && m_spinner->model()) {
        m_spinner->setVisible(true);
        m_spinner->setUnknownDuration(true);
    }
}

void SettingsItem::setTitleStretchFactor(int factor)
{
    QGraphicsGridLayout *grid = static_cast<QGraphicsGridLayout *>(layout());
    if (grid)
        grid->setColumnStretchFactor(0, factor);
}

QGraphicsWidget *SettingsItem::createSpacer()
{
    QGraphicsWidget *spacer = new QGraphicsWidget(this);
    spacer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    return spacer;
}

bool SettingsItem::hasIcon()
{
    return itemStyle() == IconWithTitle || itemStyle() == IconWithTitleAndSubtitle
           || itemStyle() == IconSwitchWithTitle || itemStyle() == IconSwitchWithTitleAndSubtitle;
}

bool SettingsItem::hasSwitch()
{
    return itemStyle() == SwitchWithTitle || itemStyle() == SwitchWithTitleAndSubtitle
           || itemStyle() == IconSwitchWithTitle || itemStyle() == IconSwitchWithTitleAndSubtitle;
}

void SettingsItem::deleteSpinner()
{
    delete m_spinner;
    m_spinner = 0;
}

SettingsItem::ItemStyle SettingsItem::itemStyle() const
{
    return m_style;
}
