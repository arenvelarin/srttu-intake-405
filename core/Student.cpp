#include "Student.h"

const std::string& Student::getNationalId() const { return nationalId; }
const std::string& Student::getFullName() const { return fullName; }
Gender Student::getGender() const { return gender; }
const std::string& Student::getPhone() const { return phone; }
int Student::getRank() const { return rank; }
int Student::getMajorCode() const { return majorCode; }
Status Student::getStatus() const { return status; }
const std::string& Student::getStudentId() const { return studentId; }

void Student::setNationalId(const std::string& value) { nationalId = value; }
void Student::setFullName(const std::string& value) { fullName = value; }
void Student::setGender(Gender value) { gender = value; }
void Student::setPhone(const std::string& value) { phone = value; }
void Student::setRank(int value) { rank = value; }
void Student::setMajorCode(int value) { majorCode = value; }
void Student::setStatus(Status value) { status = value; }
void Student::setStudentId(const std::string& value) { studentId = value; }
