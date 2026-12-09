#include "UniversitySystem.h"
#include "UniversityError.h"

namespace {
bool hasOnlyDigits(const std::string& text) {
    for (char character : text) {
        if (character < '0' || character > '9') {
            return false;
        }
    }
    return true;
}
}

UniversitySystem::UniversitySystem()
    : majors{Major(11, "Computer Engineering", 40),
             Major(12, "Electrical Engineering", 40),
             Major(13, "Mechanical Engineering", 30)} {}

int UniversitySystem::getStudentCount() const {
    return studentCount;
}

void UniversitySystem::registerStudent(const std::string& nationalId,
                                       const std::string& fullName, char gender,
                                       const std::string& phone, int rank, int majorCode) {
    if (nationalId.size() != 10 || !hasOnlyDigits(nationalId)) {
        throw UniversityError("National ID must contain exactly 10 digits.");
    }
    if (fullName.find_first_not_of(" \t\r\n") == std::string::npos ||
        fullName.find(',') != std::string::npos) {
        throw UniversityError("Name must not be blank or contain a comma.");
    }
    if (gender != 'M' && gender != 'F') {
        throw UniversityError("Gender must be M or F.");
    }
    if (phone.size() != 11 || phone.substr(0, 2) != "09" || !hasOnlyDigits(phone)) {
        throw UniversityError("Phone must contain 11 digits and start with 09.");
    }
    if (rank <= 0) {
        throw UniversityError("Rank must be positive.");
    }

    int majorIndex = -1;
    for (int i = 0; i < 3; ++i) {
        if (majors[i].getCode() == majorCode) {
            majorIndex = i;
            break;
        }
    }
    if (majorIndex == -1) {
        throw UniversityError("Invalid major code.");
    }

    int majorCount = 0;
    for (int i = 0; i < studentCount; ++i) {
        if (students[i].getNationalId() == nationalId) {
            throw UniversityError("National ID is already registered.");
        }
        if (students[i].getMajorCode() == majorCode &&
            students[i].getStatus() != Status::Rejected) {
            ++majorCount;
        }
    }
    if (majorCount >= majors[majorIndex].getCapacity()) {
        throw UniversityError("Major capacity is full.");
    }
    if (studentCount >= 100) {
        throw UniversityError("Student list is full.");
    }

    Student student;
    student.setNationalId(nationalId);
    student.setFullName(fullName);
    student.setGender(gender == 'M' ? Gender::Male : Gender::Female);
    student.setPhone(phone);
    student.setRank(rank);
    student.setMajorCode(majorCode);
    student.setStatus(Status::Registered);
    students[studentCount] = student;
    ++studentCount;
}
