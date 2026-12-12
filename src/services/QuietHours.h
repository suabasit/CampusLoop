#pragma once
#include "core/Time.h"

class QuietHours
{
private:
    int startHour;
    int endHour;

public:
    QuietHours(int start, int end);

    int getStart() const;
    int getEnd() const;
    bool containsHour(int hour) const;
    bool contains(const Time& moment) const;
};
