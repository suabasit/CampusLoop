#pragma once
#include <iostream>
#include <string>

// A campus ID such as "cs26-1042": 4 to 12 letters, digits and hyphens, with at least one digit.
class StudentId
{
private:
    std::string value;

public:
    StudentId();
    explicit StudentId(const std::string& text);

    static bool isValid(const std::string& text);

    const std::string& getValue() const;
    bool isEmpty() const;

    friend bool operator==(const StudentId& a, const StudentId& b);
    friend bool operator<(const StudentId& a, const StudentId& b);
    friend std::ostream& operator<<(std::ostream& out, const StudentId& number);
};

bool operator!=(const StudentId& a, const StudentId& b);
