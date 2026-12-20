#include "Employee.h"

Employee::Employee(const std::string& id, const std::string& pass)
    : employeeId(id), password(pass) {}

std::string Employee::getRole() const { return "Employee"; }
const std::string& Employee::getEmployeeId() const { return employeeId; }
bool Employee::authenticate(const std::string& pass) const { return password == pass; }
