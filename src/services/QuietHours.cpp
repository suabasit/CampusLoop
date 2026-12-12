#include "services/QuietHours.h"
#include "core/Platform.h"
#include <ctime>

QuietHours::QuietHours(int start, int end)
    : startHour(0), endHour(0)
{
    if (start < 0 || start > 23)
    {
        start = 22;
    }
    if (end < 0 || end > 23)
    {
        end = 7;
    }
    startHour = start;
    endHour = end;
}

int QuietHours::getStart() const
{
    return startHour;
}

int QuietHours::getEnd() const
{
    return endHour;
}

bool QuietHours::containsHour(int hour) const
{
    if (startHour == endHour)
    {
        return false;
    }
    if (startHour < endHour)
    {
        return hour >= startHour && hour < endHour;
    }
    return hour >= startHour || hour < endHour;
}

bool QuietHours::contains(const Time& moment) const
{
    std::tm parts = {};
    Platform::localTime(moment.getSeconds(), parts);
    return containsHour(parts.tm_hour);
}
