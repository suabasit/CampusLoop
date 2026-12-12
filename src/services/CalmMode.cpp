#include "services/CalmMode.h"

bool CalmMode::isOn(const Config& config)
{
    return config.getInt("calmMode", 0) == 1;
}

QuietHours CalmMode::quietHours(const Config& config)
{
    return QuietHours(config.getInt("quietStart", 22), config.getInt("quietEnd", 7));
}

bool CalmMode::isQuietNow(const Config& config)
{
    if (!isOn(config))
    {
        return false;
    }
    return quietHours(config).contains(Time::now());
}

void CalmMode::setOn(Config& config, bool value)
{
    if (value)
    {
        config.setInt("calmMode", 1);
    }
    else
    {
        config.setInt("calmMode", 0);
    }
}

void CalmMode::setQuietHours(Config& config, int start, int end)
{
    config.setInt("quietStart", start);
    config.setInt("quietEnd", end);
}
