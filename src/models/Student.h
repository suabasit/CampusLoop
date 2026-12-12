#pragma once
#include "models/Account.h"
#include "core/StudentId.h"

class Student : public Account
{
private:
    StudentId studentId;

public:
    Student();
    Student(const std::string& username, const std::string& displayName, const std::string& password, const StudentId& newStudentId);

    const StudentId& getStudentId() const;

    unsigned char getTypeTag() const override;
    std::string getTypeName() const override;
    std::string getBadge() const override;

    std::string getIdentifier() const override;

    void write(std::ostream& out) const override;
    void read(std::istream& in) override;
};