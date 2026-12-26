#include "autosyncbutton.h"
#include "settings.h"
#include "textid.h"
#include <MBanner>
#include <MButton>
#include <MDeviceProfile>
#include <MLabel>
#include <MOrientationChangeEvent>
#include <MSceneManager>
#include <QDebug>
#include <QGraphicsLinearLayout>
#include <QTimer>

AutoSyncButton::AutoSyncButton(MWidget *parent) :
    MStylableWidget(parent)
{
    setObjectName("AutoSyncButton");
    setStyleName("CommonPanelInverted");
    updating = 0;
    initWidget();
    QTimer::singleShot(0, this, SLOT(finishWidget()));
}

AutoSyncButton::~AutoSyncButton()
{
}

void AutoSyncButton::retranslateUi()
{
    label->setText(qtTrId(QtnDateAutomaticUpdate));
}

void AutoSyncButton::initWidget()
{
    label = new MLabel;
    label->setObjectName("AutoSyncLabel");
    label->setStyleName("CommonSingleTitleInverted");
    label->setTextElide(true);

    button = new MButton;
    button->setObjectName("AutoSyncToggleButton");
    button->setCheckable(true);
    button->setStyleName("CommonRightSwitchInverted");
    button->setViewType(MButton::switchType);

    layout = new QGraphicsLinearLayout(Qt::Horizontal);
    layout->setContentsMargins(0, 0, 20, 0);
    setLayout(layout);
    layout->addItem(label);
    layout->addItem(button);
    layout->setAlignment(label, Qt::AlignVCenter);
    layout->setAlignment(button, Qt::AlignVCenter);
}

void AutoSyncButton::orientationChangeEvent(MOrientationChangeEvent *event)
{
    if (event) {
        setLayoutMaxWidth(event->orientation());
    }
}

void AutoSyncButton::finishWidget()
{
    if (sceneManager()) {
        setLayoutMaxWidth(sceneManager()->orientation());
    }

    updating++;
    button->setChecked(Settings::instance()->getAutoSync());
    updating--;
    connect(button, SIGNAL(toggled(bool)), this, SLOT(toggledSlot(bool)));
    connect(button, SIGNAL(toggled(bool)), this, SIGNAL(toggled(bool)));
    connect(Settings::instance(), SIGNAL(datetimeSettingsChanged()), this, SLOT(datetimeSettingsChangedSlot()));
    retranslateUi();
}

void AutoSyncButton::setLayoutMaxWidth(M::Orientation orientation)
{
    MDeviceProfile *profile = MDeviceProfile::instance();
    if (profile) {
        const QSize size = profile->resolution();
        if (orientation == M::Portrait) {
            layout->setMaximumWidth(qMin(size.width(), size.height()));
        } else {
            layout->setMaximumWidth(qMax(size.width(), size.height()));
        }
    }
}

void AutoSyncButton::toggledSlot(bool checked)
{
    Settings *settings = Settings::instance();
    if (updating) {
        return;
    }
    bool ok = settings->setAutoSync(checked);
    if (!ok && checked) {
        if (!settings->isSimInserted()) {
            MBanner *banner = new MBanner;
            banner->setTitle(qtTrId(QtnDateNoSim));
            banner->setStyleName("InformationBanner");
            banner->appear(MSceneWindow::DestroyWhenDone);
        } else {
            MBanner *banner = new MBanner;
            banner->setTitle(qtTrId(QtnDateTryLater));
            banner->setStyleName("InformationBanner");
            banner->appear(MSceneWindow::DestroyWhenDone);
        }
        button->setChecked(false);
    }
    qDebug() << "toggled" << (checked ? "on" : "off");
}

void AutoSyncButton::datetimeSettingsChangedSlot()
{
    updating++;
    button->setChecked(Settings::instance()->getAutoSync());
    updating--;
}
