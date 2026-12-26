#include "displaylangbrief.h"
#include "dcpdisplaylangconf.h"
#include "message.h"

DisplayLangBrief::DisplayLangBrief()
{
    DCP_FUNC_START
    connect(DcpDisplayLangConf::instance(), SIGNAL(displayLanguageChanged()), this, SIGNAL(valuesChanged()));
    DCP_FUNC_END
}

QString DisplayLangBrief::valueText() const
{
    DCP_FUNC_START
    QString name = DcpDisplayLangConf::fullName(DcpDisplayLangConf::instance()->displayLanguage());
    DCP_FUNC_END
    return name;
}
