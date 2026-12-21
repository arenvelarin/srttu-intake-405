#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include "Person.h"

class Employee : public Person {
private:
    std::string employeeId;
    std::string password;

public:
    Employee(const std::string& id, const std::string& pass);
    std::string getRole() const override;
    const std::string& getEmployeeId() const;
    bool authenticate(const std::string& pass) const;
};

#endif
