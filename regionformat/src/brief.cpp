#include "brief.h"
#include "businesslogic.h"
#include "regionconf.h"
#include "textid.h"

Brief::Brief()
{
    connect(BusinessLogic::instance(), SIGNAL(regionChanged()), this, SIGNAL(valuesChanged()));
}

QString Brief::titleText() const
{
    return qtTrId(TextId::BriefTitle);
}

QString Brief::valueText() const
{
    QString region = BusinessLogic::instance()->getRegion();
    RegionConf conf;
    return conf.fastRegionName(region);
}
