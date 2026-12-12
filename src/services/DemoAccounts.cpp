#include "services/DemoAccounts.h"
#include "core/Exceptions.h"

const DemoAccount& DemoAccounts::at(int index)
{
    static const DemoAccount accounts[count] =
    {
        { "Student", "ayesha_r", "password1" },
        { "Faculty", "dr_ahmed", "faculty1" },
        { "Society", "robotics_soc", "robotics1" },
        { "Admin", "admin", "admin123" }
    };
    if (index < 0 || index >= count)
    {
        throw AppException("There is no such demo account");
    }
    return accounts[index];
}
