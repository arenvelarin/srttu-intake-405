#include "Person.h"

const std::string& Person::getNationalId() const { return nationalId; }
const std::string& Person::getFullName() const { return fullName; }
const std::string& Person::getPhone() const { return phone; }
void Person::setNationalId(const std::string& value) { nationalId = value; }
void Person::setFullName(const std::string& value) { fullName = value; }
void Person::setPhone(const std::string& value) { phone = value; }
