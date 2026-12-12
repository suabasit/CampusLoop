#include "models/Society.h"
#include "core/BinaryIO.h"
#include "core/Exceptions.h"

Society::Society()
    : Account(), description("")
{
}

Society::Society(const std::string& username, const std::string& displayName, const std::string& password, const std::string& about)
    : Account(username, displayName, password), description("")
{
    setDescription(about);
}

const std::string& Society::getDescription() const
{
    return description;
}

void Society::setDescription(const std::string& value)
{
    if (value.length() > 200)
    {
        throw ValidationException("Society description is too long");
    }
    description = value;
}

unsigned char Society::getTypeTag() const
{
    return TypeSociety;
}

std::string Society::getTypeName() const
{
    return "Society";
}

std::string Society::getBadge() const
{
    return "Society";
}

bool Society::canPostNotice() const
{
    return true;
}

void Society::write(std::ostream& out) const
{
    Account::write(out);
    BinaryIO::writeString(out, description);
}

void Society::read(std::istream& in)
{
    Account::read(in);
    setDescription(BinaryIO::readString(in));
}