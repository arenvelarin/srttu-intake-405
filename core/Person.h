#ifndef PERSON_H
#define PERSON_H

#include <string>

class Person {
private:
    std::string nationalId;
    std::string fullName;
    std::string phone;

public:
    virtual ~Person() = default;
    virtual std::string getRole() const = 0;

    const std::string& getNationalId() const;
    const std::string& getFullName() const;
    const std::string& getPhone() const;
    void setNationalId(const std::string& value);
    void setFullName(const std::string& value);
    void setPhone(const std::string& value);
};

#endif
