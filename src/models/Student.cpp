#include "models/Student.h"
#include "core/BinaryIO.h"

Student::Student()
    : Account()
{
}

Student::Student(const std::string& username, const std::string& displayName, const std::string& password, const StudentId& newStudentId)
    : Account(username, displayName, password), studentId(newStudentId)
{
}

const StudentId& Student::getStudentId() const
{
    return studentId;
}

unsigned char Student::getTypeTag() const
{
    return TypeStudent;
}

std::string Student::getTypeName() const
{
    return "Student";
}

std::string Student::getBadge() const
{
    return "Student";
}

void Student::write(std::ostream& out) const
{
    Account::write(out);
    BinaryIO::writeString(out, studentId.getValue());
}

void Student::read(std::istream& in)
{
    Account::read(in);
    studentId = StudentId(BinaryIO::readString(in));
}

std::string Student::getIdentifier() const
{
    return studentId.getValue();
}