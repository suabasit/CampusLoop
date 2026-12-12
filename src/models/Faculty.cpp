#include "models/Faculty.h"
#include "core/BinaryIO.h"
#include "core/Exceptions.h"

Faculty::Faculty()
    : Account(), department("")
{
}

Faculty::Faculty(const std::string& username, const std::string& displayName, const std::string& password, const std::string& departmentName)
    : Account(username, displayName, password), department("")
{
    setDepartment(departmentName);
}

const std::string& Faculty::getDepartment() const
{
    return department;
}

void Faculty::setDepartment(const std::string& value)
{
    if (value.length() > 50)
    {
        throw ValidationException("Department name is too long");
    }
    department = value;
}

unsigned char Faculty::getTypeTag() const
{
    return TypeFaculty;
}

std::string Faculty::getTypeName() const
{
    return "Faculty";
}

std::string Faculty::getBadge() const
{
    return "Faculty";
}

bool Faculty::canPostNotice() const
{
    return true;
}

void Faculty::write(std::ostream& out) const
{
    Account::write(out);
    BinaryIO::writeString(out, department);
}

void Faculty::read(std::istream& in)
{
    Account::read(in);
    setDepartment(BinaryIO::readString(in));
}