#include "Student.h"
#include <ostream>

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

bool Student::operator==(const Student& other) const {
    return nationalId == other.nationalId;
}

bool Student::operator<(const Student& other) const {
    return rank < other.rank;
}

std::ostream& operator<<(std::ostream& out, const Student& student) {
    const char* statusText = "Registered";
    if (student.getStatus() == Status::Confirmed) {
        statusText = "Confirmed";
    } else if (student.getStatus() == Status::Rejected) {
        statusText = "Rejected";
    }

    out << '[' << (student.getStudentId().empty() ? "--------" : student.getStudentId())
        << "] " << student.getFullName()
        << " (" << (student.getGender() == Gender::Male ? 'M' : 'F') << ')'
        << " | Major: " << student.getMajorCode()
        << " | Rank: " << student.getRank()
        << " | " << statusText;
    return out;
}
