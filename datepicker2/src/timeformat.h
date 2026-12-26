#ifndef TIMEFORMAT_H
#define TIMEFORMAT_H

#include <MLocale>

// getDefault() is protected in MLocale
class DefaultLocale : public MLocale
{
public:
    static MLocale *instance();
    static TimeFormat24h currentTimeFormat24h();
};

#endif
