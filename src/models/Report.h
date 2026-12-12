#pragma once
#include <iostream>
#include <string>
#include "core/Time.h"

class Report
{
private:
    int postId;
    int reporterId;
    std::string reason;
    Time createdAt;

public:
    Report();
    Report(int post, int reporter, const std::string& why);

    static int reasonCount();
    static const char* reasonAt(int index);
    static bool isValidReason(const std::string& text);

    int getPostId() const;
    int getReporterId() const;
    const std::string& getReason() const;
    const Time& getCreatedAt() const;

    friend std::ostream& operator<<(std::ostream& out, const Report& report);
    friend std::istream& operator>>(std::istream& in, Report& report);
};