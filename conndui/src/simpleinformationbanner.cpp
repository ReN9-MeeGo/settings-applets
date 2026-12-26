#include "simpleinformationbanner.h"

namespace ConnUi {

SimpleInformationBanner *SimpleInformationBanner::show(const QString &text, int)
{
    SimpleInformationBanner *banner = new SimpleInformationBanner(text);
    banner->setStyleName("InformationBanner");
    banner->appear(MSceneWindow::DestroyWhenDone);
    return banner;
}

SimpleInformationBanner::SimpleInformationBanner(const QString &text)
{
    setTitle(text);
}

void SimpleInformationBanner::notificationTimeout()
{
}

SimpleInformationBanner::~SimpleInformationBanner()
{
}

void SimpleInformationBanner::show(const QString &text, const QString &iconId)
{
    SimpleInformationBanner *banner = new SimpleInformationBanner(text);
    banner->setIconID(iconId);
    banner->setStyleName("SystemBanner");
    banner->appear(MSceneWindow::DestroyWhenDone);
}

}
