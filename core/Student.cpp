#include "Student.h"
#include "Diploma.h"
#include "NationalCard.h"
#include "InvalidInputError.h"
#include "OperationError.h"
#include <ostream>

Student::Student(const Student& other) : Student() {
    *this = other;
}

Student& Student::operator=(const Student& other) {
    if (this == &other) return *this;
    Person::operator=(other);
    gender = other.gender;
    rank = other.rank;
    majorCode = other.majorCode;
    status = other.status;
    studentId = other.studentId;
    wantsDorm = other.wantsDorm;

    Document* copies[2] = {nullptr, nullptr};
    try {
        for (int i = 0; i < 2; ++i) {
            if (other.docs[i] != nullptr) copies[i] = other.docs[i]->clone();
        }
    } catch (...) {
        delete copies[0];
        delete copies[1];
        throw;
    }
    clearDocuments();
    docs[0] = copies[0];
    docs[1] = copies[1];
    return *this;
}

Student::~Student() { clearDocuments(); }

void Student::clearDocuments() {
    for (int i = 0; i < 2; ++i) {
        delete docs[i];
        docs[i] = nullptr;
    }
}

void Student::saveNationalCard(const std::string& number) {
    delete docs[0];
    docs[0] = nullptr;
    docs[0] = new NationalCard(number);
}

void Student::saveDiploma(double grade, int year) {
    delete docs[1];
    docs[1] = nullptr;
    docs[1] = new Diploma(grade, year);
}

const Document* Student::getDocument(int slot) const {
    if (slot < 0 || slot >= 2) throw InvalidInputError("Invalid document slot.");
    return docs[slot];
}

void Student::checkDocuments() const {
    for (int i = 0; i < 2; ++i) {
        if (docs[i] == nullptr) throw OperationError("Missing required document before confirmation.");
    }
    for (int i = 0; i < 2; ++i) {
        if (!docs[i]->isValid(*this)) throw OperationError("Invalid document: " + docs[i]->getType());
    }
}

std::string Student::getRole() const { return "Student"; }
Gender Student::getGender() const { return gender; }
int Student::getRank() const { return rank; }
int Student::getMajorCode() const { return majorCode; }
Status Student::getStatus() const { return status; }
const std::string& Student::getStudentId() const { return studentId; }

void Student::setGender(Gender value) { gender = value; }
void Student::setRank(int value) { rank = value; }
void Student::setMajorCode(int value) { majorCode = value; }
void Student::setStatus(Status value) { status = value; }
bool Student::getWantsDorm() const { return wantsDorm; }
void Student::setWantsDorm(bool value) { wantsDorm = value; }
void Student::setStudentId(const std::string& value) { studentId = value; }

bool Student::operator==(const Student& other) const {
    return getNationalId() == other.getNationalId();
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
        << " | Dorm: " << (student.getWantsDorm() ? "Yes" : "No")
        << " | " << statusText;
    return out;
}
