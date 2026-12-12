#pragma once
#include <iostream>
#include <string>

class Time
{
private:
    long long seconds;

public:
    Time();
    explicit Time(long long value);

    static Time now();
    static bool parse(const std::string& date, const std::string& clock, Time& result);

    long long getSeconds() const;

    Time operator+(long long extra) const;
    long long operator-(const Time& other) const;

    std::string toLabel() const;
    std::string toDateString() const;
    std::string toClockString() const;
    long long dayNumber() const;

    friend bool operator<(const Time& a, const Time& b);
    friend bool operator==(const Time& a, const Time& b);
    friend std::ostream& operator<<(std::ostream& out, const Time& value);
};

bool operator>(const Time& a, const Time& b);
bool operator<=(const Time& a, const Time& b);
bool operator>=(const Time& a, const Time& b);
bool operator!=(const Time& a, const Time& b);