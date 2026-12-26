#include "timeformat.h"

MLocale::TimeFormat24h DefaultLocale::currentTimeFormat24h()
{
    MLocale *locale = instance();
    MLocale::TimeFormat24h format = locale->timeFormat24h();
    if (format == MLocale::LocaleDefaultTimeFormat24h)
        format = locale->defaultTimeFormat24h();
    return format;
}

MLocale *DefaultLocale::instance()
{
    return &getDefault();
}
