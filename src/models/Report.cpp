#include "models/Report.h"
#include "core/Exceptions.h"
#include <cctype>

namespace
{
    const int reasonTotal = 5;

    const char* reasons[reasonTotal] =
    {
        "Spam", "Harassment", "Inappropriate content", "False information", "Something else"
    };

    bool readNumber(const std::string& line, const std::string& key, long long& value)
    {
        size_t at = line.find(key);
        if (at == std::string::npos)
        {
            return false;
        }
        size_t start = at + key.length();
        size_t end = start;
        while (end < line.length() && std::isdigit(static_cast<unsigned char>(line[end])))
        {
            end++;
        }
        if (end == start)
        {
            return false;
        }
        try
        {
            value = std::stoll(line.substr(start, end - start));
        }
        catch (...)
        {
            return false;
        }
        return true;
    }
}

Report::Report()
    : postId(0), reporterId(0), reason(""), createdAt(Time::now())
{
}

Report::Report(int post, int reporter, const std::string& why)
    : postId(post), reporterId(reporter), reason(why), createdAt(Time::now())
{
    if (post <= 0 || reporter <= 0)
    {
        throw ValidationException("A report needs a post and a reporter");
    }
    if (!isValidReason(why))
    {
        throw ValidationException("Choose a reason for the report");
    }
}

int Report::reasonCount()
{
    return reasonTotal;
}

const char* Report::reasonAt(int index)
{
    return reasons[index];
}

bool Report::isValidReason(const std::string& text)
{
    for (int i = 0; i < reasonTotal; i++)
    {
        if (text == reasons[i])
        {
            return true;
        }
    }
    return false;
}

int Report::getPostId() const
{
    return postId;
}

int Report::getReporterId() const
{
    return reporterId;
}

const std::string& Report::getReason() const
{
    return reason;
}

const Time& Report::getCreatedAt() const
{
    return createdAt;
}

std::ostream& operator<<(std::ostream& out, const Report& report)
{
    out << "post=" << report.postId << " reporter=" << report.reporterId;
    out << " time=" << report.createdAt.getSeconds() << " reason=" << report.reason;
    return out;
}

std::istream& operator>>(std::istream& in, Report& report)
{
    std::string line;
    if (!std::getline(in, line))
    {
        return in;
    }
    long long post = 0;
    long long reporter = 0;
    long long when = 0;
    size_t reasonAt = line.find("reason=");
    if (!readNumber(line, "post=", post) || !readNumber(line, "reporter=", reporter) || !readNumber(line, "time=", when) || reasonAt == std::string::npos)
    {
        in.setstate(std::ios::failbit);
        return in;
    }
    std::string why = line.substr(reasonAt + 7);
    if (post <= 0 || reporter <= 0 || !Report::isValidReason(why))
    {
        in.setstate(std::ios::failbit);
        return in;
    }
    report.postId = static_cast<int>(post);
    report.reporterId = static_cast<int>(reporter);
    report.reason = why;
    report.createdAt = Time(when);
    return in;
}