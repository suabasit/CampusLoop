#include "core/StudentId.h"
#include "core/Exceptions.h"
#include <cctype>

StudentId::StudentId()
    : value("")
{
}

StudentId::StudentId(const std::string& text)
{
    std::string cleaned = text;
    for (size_t i = 0; i < cleaned.length(); i++)
    {
        cleaned[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(cleaned[i])));
    }
    if (!isValid(cleaned))
    {
        throw ValidationException("Student ID must be 4 to 12 letters and digits, like cs26-1042");
    }
    value = cleaned;
}

bool StudentId::isValid(const std::string& text)
{
    if (text.length() < 4 || text.length() > 12)
    {
        return false;
    }
    bool hasDigit = false;
    for (size_t i = 0; i < text.length(); i++)
    {
        unsigned char c = static_cast<unsigned char>(text[i]);
        if (std::isdigit(c))
        {
            hasDigit = true;
        }
        else if (c == '-')
        {
            if (i == 0 || i == text.length() - 1 || text[i - 1] == '-')
            {
                return false;
            }
        }
        else if (!std::isalpha(c))
        {
            return false;
        }
    }
    return hasDigit;
}

const std::string& StudentId::getValue() const
{
    return value;
}

bool StudentId::isEmpty() const
{
    return value.empty();
}

bool operator==(const StudentId& a, const StudentId& b)
{
    return a.value == b.value;
}

bool operator<(const StudentId& a, const StudentId& b)
{
    return a.value < b.value;
}

bool operator!=(const StudentId& a, const StudentId& b)
{
    return !(a == b);
}

std::ostream& operator<<(std::ostream& out, const StudentId& number)
{
    out << number.value;
    return out;
}
