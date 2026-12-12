#include "core/Time.h"
#include "core/Platform.h"
#include <ctime>

namespace
{
    const char* monthNames[12] =
    {
        "Jan", "Feb", "Mar", "Apr", "May", "Jun",
        "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"
    };

    std::tm toLocal(long long seconds)
    {
        std::tm result = {};
        Platform::localTime(seconds, result);
        return result;
    }

    long long midnightOf(std::tm value)
    {
        value.tm_hour = 0;
        value.tm_min = 0;
        value.tm_sec = 0;
        value.tm_isdst = -1;
        return static_cast<long long>(std::mktime(&value));
    }

    std::string twoDigits(int number)
    {
        if (number < 10)
        {
            return "0" + std::to_string(number);
        }
        return std::to_string(number);
    }
}

Time::Time()
    : seconds(0)
{
}

Time::Time(long long value)
    : seconds(value)
{
}

Time Time::now()
{
    return Time(static_cast<long long>(std::time(nullptr)));
}

long long Time::getSeconds() const
{
    return seconds;
}

Time Time::operator+(long long extra) const
{
    return Time(seconds + extra);
}

long long Time::operator-(const Time& other) const
{
    return seconds - other.seconds;
}

std::string Time::toLabel() const
{
    long long current = Time::now().seconds;
    long long diff = current - seconds;
    if (diff < 0)
    {
        diff = 0;
    }
    if (diff < 60)
    {
        return "Just now";
    }
    if (diff < 3600)
    {
        return std::to_string(diff / 60) + " min ago";
    }
    if (diff < 86400)
    {
        return std::to_string(diff / 3600) + " h ago";
    }

    std::tm then = toLocal(seconds);
    std::tm today = toLocal(current);
    long long days = (midnightOf(today) - midnightOf(then) + 43200) / 86400;
    if (days == 1)
    {
        return "Yesterday";
    }

    std::string label = std::to_string(then.tm_mday) + " " + monthNames[then.tm_mon];
    if (then.tm_year != today.tm_year)
    {
        label = label + " " + std::to_string(then.tm_year + 1900);
    }
    return label;
}

std::string Time::toDateString() const
{
    std::tm parts = toLocal(seconds);
    return std::to_string(parts.tm_mday) + " " + monthNames[parts.tm_mon] + " " + std::to_string(parts.tm_year + 1900);
}

std::string Time::toClockString() const
{
    std::tm parts = toLocal(seconds);
    return twoDigits(parts.tm_hour) + ":" + twoDigits(parts.tm_min);
}

bool operator<(const Time& a, const Time& b)
{
    return a.seconds < b.seconds;
}

bool operator==(const Time& a, const Time& b)
{
    return a.seconds == b.seconds;
}

bool operator>(const Time& a, const Time& b)
{
    return b < a;
}

bool operator<=(const Time& a, const Time& b)
{
    return !(b < a);
}

bool operator>=(const Time& a, const Time& b)
{
    return !(a < b);
}

bool operator!=(const Time& a, const Time& b)
{
    return !(a == b);
}

std::ostream& operator<<(std::ostream& out, const Time& value)
{
    out << value.toDateString() << " " << value.toClockString();
    return out;
}

long long Time::dayNumber() const
{
    std::tm parts = toLocal(seconds);
    return (midnightOf(parts) + 43200) / 86400;
}

namespace
{
    bool readNumber(const std::string& text, size_t start, size_t length, int& value)
    {
        if (start + length > text.length())
        {
            return false;
        }
        value = 0;
        for (size_t i = start; i < start + length; i++)
        {
            char c = text[i];
            if (c < '0' || c > '9')
            {
                return false;
            }
            value = value * 10 + (c - '0');
        }
        return true;
    }
}

bool Time::parse(const std::string& date, const std::string& clock, Time& result)
{
    if (date.length() != 10 || date[4] != '-' || date[7] != '-')
    {
        return false;
    }
    if (clock.length() != 5 || clock[2] != ':')
    {
        return false;
    }
    int year = 0;
    int month = 0;
    int day = 0;
    int hour = 0;
    int minute = 0;
    if (!readNumber(date, 0, 4, year) || !readNumber(date, 5, 2, month) || !readNumber(date, 8, 2, day))
    {
        return false;
    }
    if (!readNumber(clock, 0, 2, hour) || !readNumber(clock, 3, 2, minute))
    {
        return false;
    }
    if (year < 1970 || year > 2100 || month < 1 || month > 12 || day < 1 || day > 31)
    {
        return false;
    }
    if (hour > 23 || minute > 59)
    {
        return false;
    }

    std::tm parts = {};
    parts.tm_year = year - 1900;
    parts.tm_mon = month - 1;
    parts.tm_mday = day;
    parts.tm_hour = hour;
    parts.tm_min = minute;
    parts.tm_sec = 0;
    parts.tm_isdst = -1;
    std::time_t raw = std::mktime(&parts);
    if (raw == static_cast<std::time_t>(-1))
    {
        return false;
    }
    if (parts.tm_mday != day || parts.tm_mon != month - 1)
    {
        return false;
    }
    result = Time(static_cast<long long>(raw));
    return true;
}
