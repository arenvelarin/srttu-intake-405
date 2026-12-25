#include "UniversitySystem.h"
#include "InvalidInputError.h"
#include "NotFoundError.h"
#include "OperationError.h"
#include <utility>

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

int UniversitySystem::nextStudentNumber[3] = {1, 1, 1};

UniversitySystem::UniversitySystem()
    : majors{Major(11, "Computer Engineering", 40),
             Major(12, "Electrical Engineering", 40),
             Major(13, "Mechanical Engineering", 30)},
      students(new Student*[10]{}), capacity(10) {}

UniversitySystem::UniversitySystem(const UniversitySystem& other)
    : majors{other.majors[0], other.majors[1], other.majors[2]},
      students(new Student*[other.capacity]{}), capacity(other.capacity) {
    try {
        for (; studentCount < other.studentCount; ++studentCount) {
            students[studentCount] = new Student(*other.students[studentCount]);
        }
    } catch (...) {
        clearStudents();
        throw;
    }
}

UniversitySystem& UniversitySystem::operator=(const UniversitySystem& other) {
    if (this == &other) return *this;
    UniversitySystem copy(other);
    // The copied object now owns the old data and frees it on return.
    for (int i = 0; i < 3; ++i) std::swap(majors[i], copy.majors[i]);
    std::swap(students, copy.students);
    std::swap(capacity, copy.capacity);
    std::swap(studentCount, copy.studentCount);
    return *this;
}

UniversitySystem::~UniversitySystem() { clearStudents(); }

void UniversitySystem::clearStudents() {
    for (int i = 0; i < studentCount; ++i) delete students[i];
    delete[] students;
}

void UniversitySystem::resize() {
    int newCapacity = capacity * 2;
    Student** larger = new Student*[newCapacity]{};
    for (int i = 0; i < studentCount; ++i) larger[i] = students[i];
    delete[] students;
    students = larger;
    capacity = newCapacity;
}

int UniversitySystem::getStudentCount() const {
    return studentCount;
}

void UniversitySystem::registerStudent(const std::string& nationalId,
                                       const std::string& fullName, char gender,
                                       const std::string& phone, int rank, int majorCode,
                                       bool wantsDorm) {
    if (nationalId.size() != 10 || !hasOnlyDigits(nationalId)) {
        throw InvalidInputError("National ID must contain exactly 10 digits.");
    }
    if (fullName.find_first_not_of(" \t\r\n") == std::string::npos ||
        fullName.find(',') != std::string::npos) {
        throw InvalidInputError("Name must not be blank or contain a comma.");
    }
    if (gender != 'M' && gender != 'F') {
        throw InvalidInputError("Gender must be M or F.");
    }
    if (phone.size() != 11 || phone.substr(0, 2) != "09" || !hasOnlyDigits(phone)) {
        throw InvalidInputError("Phone must contain 11 digits and start with 09.");
    }
    if (rank <= 0) {
        throw InvalidInputError("Rank must be positive.");
    }

    int majorIndex = -1;
    for (int i = 0; i < 3; ++i) {
        if (majors[i].getCode() == majorCode) {
            majorIndex = i;
            break;
        }
    }
    if (majorIndex == -1) {
        throw NotFoundError("Invalid major code.");
    }

    int majorCount = 0;
    for (int i = 0; i < studentCount; ++i) {
        if (students[i]->getNationalId() == nationalId) {
            throw OperationError("National ID is already registered.");
        }
        if (students[i]->getMajorCode() == majorCode &&
            students[i]->getStatus() != Status::Rejected) {
            ++majorCount;
        }
    }
    if (majorCount >= majors[majorIndex].getCapacity()) {
        throw OperationError("Major capacity is full.");
    }
    if (studentCount == capacity) resize();

    Student student;
    student.setNationalId(nationalId);
    student.setFullName(fullName);
    student.setGender(gender == 'M' ? Gender::Male : Gender::Female);
    student.setPhone(phone);
    student.setRank(rank);
    student.setMajorCode(majorCode);
    student.setStatus(Status::Registered);
    student.setWantsDorm(wantsDorm);
    students[studentCount] = new Student(student);
    ++studentCount;
}

int UniversitySystem::findStudentIndex(const std::string& nationalId) const {
    for (int i = 0; i < studentCount; ++i) {
        if (students[i]->getNationalId() == nationalId) {
            return i;
        }
    }
    throw NotFoundError("Student not found.");
}

void UniversitySystem::addDocument(const std::string& nationalId, int type,
                                   const std::string& cardNumber, double grade, int year) {
    Student& student = *students[findStudentIndex(nationalId)];
    if (student.getStatus() != Status::Registered) {
        throw OperationError("Documents can only be changed for registered students.");
    }
    switch (type) {
        case 1:
            if (cardNumber.size() != 10 || !hasOnlyDigits(cardNumber)) {
                throw InvalidInputError("Card number must contain exactly 10 digits.");
            }
            student.saveNationalCard(cardNumber);
            break;
        case 2:
            student.saveDiploma(grade, year);
            break;
        default:
            throw InvalidInputError("Invalid document type.");
    }
}

std::string UniversitySystem::confirmStudent(const std::string& nationalId) {
    Student& student = *students[findStudentIndex(nationalId)];
    if (student.getStatus() != Status::Registered) {
        throw OperationError("Only registered students can be confirmed.");
    }

    student.checkDocuments();

    // Registration already checked that the major code is 11, 12, or 13.
    int majorIndex = student.getMajorCode() - 11;
    int& nextNumber = nextStudentNumber[majorIndex];
    if (nextNumber > 999) {
        throw OperationError("No more student numbers for this major.");
    }
    std::string serial = std::to_string(nextNumber);
    std::string studentId = "405" + std::to_string(student.getMajorCode())
                          + std::string(3 - serial.size(), '0') + serial;
    student.setStudentId(studentId);
    student.setStatus(Status::Confirmed);
    ++nextNumber;
    return studentId;
}

void UniversitySystem::rejectStudent(const std::string& nationalId) {
    Student& student = *students[findStudentIndex(nationalId)];
    if (student.getStatus() == Status::Rejected) {
        throw OperationError("Student is already rejected.");
    }
    student.setStatus(Status::Rejected);
}

const Student& UniversitySystem::findStudent(const std::string& nationalId) const {
    return *students[findStudentIndex(nationalId)];
}

const Student& UniversitySystem::getStudent(int index) const {
    if (index < 0 || index >= studentCount) {
        throw InvalidInputError("Invalid student index.");
    }
    return *students[index];
}

MajorReport UniversitySystem::getMajorReport(int majorCode) const {
    if (majorCode != 11 && majorCode != 12 && majorCode != 13) {
        throw NotFoundError("Invalid major code.");
    }

    MajorReport report;
    double totalRank = 0.0;
    for (int i = 0; i < studentCount; ++i) {
        const Student& student = *students[i];
        if (student.getMajorCode() == majorCode && student.getStatus() == Status::Confirmed) {
            int rank = student.getRank();
            if (report.confirmedCount == 0 || rank < report.bestRank) {
                report.bestRank = rank;
            }
            totalRank += rank;
            ++report.confirmedCount;
        }
    }
    if (report.confirmedCount > 0) {
        report.averageRank = totalRank / report.confirmedCount;
    }
    return report;
}

int UniversitySystem::buildSections(int majorCode, Section (&sections)[5]) const {
    if (majorCode != 11 && majorCode != 12 && majorCode != 13) {
        throw NotFoundError("Invalid major code.");
    }

    // No major has more than 40 occupied seats.
    const Student* confirmed[40] = {};
    int count = 0;
    for (int i = 0; i < studentCount; ++i) {
        if (students[i]->getMajorCode() == majorCode &&
            students[i]->getStatus() == Status::Confirmed) {
            confirmed[count++] = students[i];
        }
    }

    for (int end = count - 1; end > 0; --end) {
        for (int i = 0; i < end; ++i) {
            if (*confirmed[i + 1] < *confirmed[i]) {
                const Student* temp = confirmed[i];
                confirmed[i] = confirmed[i + 1];
                confirmed[i + 1] = temp;
            }
        }
    }

    const int groupCount = (count + 19) / 20;
    for (int i = 0; i < 5; ++i) {
        sections[i] = Section();
        if (i < groupCount) {
            sections[i].setId(std::to_string(majorCode) + "-" + static_cast<char>('A' + i));
        }
    }
    for (int i = 0; i < count; ++i) {
        sections[i % groupCount] += *confirmed[i];
    }
    return groupCount;
}

Dormitory UniversitySystem::allocateDormitory(Gender gender) const {
    Dormitory dorm(gender == Gender::Male ? "Lavizan-Boys" : "Lavizan-Girls");
    for (int i = 0; i < studentCount; ++i) {
        const Student& student = *students[i];
        if (student.getStatus() == Status::Confirmed && student.getWantsDorm() &&
            student.getGender() == gender) {
            dorm.addApplicant(student);
        }
    }
    dorm.sortByRank();
    return dorm;
}
