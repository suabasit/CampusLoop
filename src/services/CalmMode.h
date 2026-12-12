#pragma once
#include "services/Config.h"
#include "services/QuietHours.h"

class CalmMode
{
public:
    static bool isOn(const Config& config);
    static QuietHours quietHours(const Config& config);
    static bool isQuietNow(const Config& config);
    static void setOn(Config& config, bool value);
    static void setQuietHours(Config& config, int start, int end);
};
