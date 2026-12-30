#include <iostream>
#include <sstream>
#include <string>
#include "../core/Employee.h"
#include "../core/UniversitySystem.h"
#include "../core/InvalidInputError.h"

std::string readLine(const char* prompt) {
    std::cout << prompt;
    std::string value;
    std::getline(std::cin, value);
    return value;
}

int readNumber(const char* prompt) {
    std::istringstream input(readLine(prompt));
    int number;
    char extra;
    if (!(input >> number) || (input >> extra)) {
        throw InvalidInputError("Enter a valid integer.");
    }
    return number;
}

void registerStudent(UniversitySystem& system) {
    std::string id = readLine("National ID: ");
    std::string name = readLine("Full name: ");
    std::string gender = readLine("Gender (M/F): ");
    if (gender.size() != 1) {
        throw InvalidInputError("Gender must be M or F.");
    }
    std::string phone = readLine("Phone: ");
    int rank = readNumber("Rank: ");
    int major = readNumber("Major code (11/12/13): ");
    std::string wantsDorm = readLine("Request dormitory (Y/N): ");
    if (wantsDorm != "Y" && wantsDorm != "N") {
        throw InvalidInputError("Enter Y or N.");
    }
    system.registerStudent(id, name, gender[0], phone, rank, major, wantsDorm == "Y");
    std::cout << "Student registered.\n";
}

void changeStatus(UniversitySystem& system) {
    int action = readNumber("1. Confirm  2. Reject: ");
    if (action != 1 && action != 2) {
        throw InvalidInputError("Choose 1 or 2.");
    }
    std::string id = readLine("National ID: ");
    if (action == 1) {
        std::string studentId = system.confirmStudent(id);
        std::cout << "Student ID: " << studentId << '\n';
    } else {
        system.rejectStudent(id);
        std::cout << "Student rejected.\n";
    }
}

double readDecimal(const char* prompt) {
    std::istringstream input(readLine(prompt));
    double number;
    char extra;
    if (!(input >> number) || (input >> extra)) {
        throw InvalidInputError("Enter a valid number.");
    }
    return number;
}

void addDocument(UniversitySystem& system) {
    std::string id = readLine("National ID: ");
    int type = readNumber("1. National Card  2. Diploma: ");
    if (type == 1) {
        system.addDocument(id, type, readLine("Card number: "), 0.0, 0);
    } else if (type == 2) {
        double grade = readDecimal("Diploma grade: ");
        int year = readNumber("Graduation year: ");
        system.addDocument(id, type, "", grade, year);
    } else {
        throw InvalidInputError("Choose 1 or 2.");
    }
    std::cout << "Document saved. It will be checked during confirmation.\n";
}

void searchOrList(const UniversitySystem& system) {
    int action = readNumber("1. Search  2. List all: ");
    if (action == 1) {
        std::string id = readLine("National ID: ");
        std::cout << system.findStudent(id) << '\n';
    } else if (action == 2) {
        if (system.getStudentCount() == 0) {
            std::cout << "No students registered.\n";
        }
        for (int i = 0; i < system.getStudentCount(); ++i) {
            std::cout << system.getStudent(i) << '\n';
        }
    } else {
        throw InvalidInputError("Choose 1 or 2.");
    }
}

void showSections(const UniversitySystem& system) {
    int major = readNumber("Major code (11/12/13): ");
    Section sections[5];
    int count = system.buildSections(major, sections);
    if (count == 0) {
        std::cout << "No confirmed students in this major.\n";
    }
    for (int i = 0; i < count; ++i) {
        const Section& section = sections[i];
        std::cout << "Section " << section.getId() << " (" << section.getCount() << " students)\n";
        for (int j = 0; j < section.getCount(); ++j) {
            std::cout << section.getStudent(j) << '\n';
        }
    }
}

void showReports(const UniversitySystem& system) {
    for (int major = 11; major <= 13; ++major) {
        MajorReport report = system.getMajorReport(major);
        std::cout << "Major " << major << " | Confirmed: " << report.confirmedCount;
        if (report.confirmedCount > 0) {
            std::cout << " | Average rank: " << report.averageRank
                      << " | Best rank: " << report.bestRank;
        } else {
            std::cout << " | Average rank: N/A | Best rank: N/A";
        }
        std::cout << '\n';
    }
}

void showDormitory(const Dormitory& dorm) {
    std::cout << dorm.getName() << "\nAccepted (" << dorm.getAcceptedCount() << "):\n";
    for (int i = 0; i < dorm.getAcceptedCount(); ++i) {
        std::cout << dorm.getAccepted(i) << '\n';
    }
    std::cout << "Waitlist (" << dorm.getWaitlistCount() << "):\n";
    for (int i = 0; i < dorm.getWaitlistCount(); ++i) {
        std::cout << dorm.getWaitlisted(i) << '\n';
    }
}

int main() {
    Employee employee("E01", "admin");
    std::string employeeId = readLine("Employee ID: ");
    std::string password = readLine("Password: ");
    if (!std::cin || employeeId != employee.getEmployeeId() || !employee.authenticate(password)) {
        std::cout << "Login failed.\n";
        return 1;
    }
    UniversitySystem system;
    while (std::cin) {
        std::cout << "\n=== SRTTU Lavizan - University Intake System (405) ===\n"
                  << "1. Register Student\n"
                  << "2. Confirm / Reject Student\n"
                  << "3. Search & List Students\n"
                  << "4. Build & Show Sections\n"
                  << "5. Major Report\n"
                  << "6. Add Document\n"
                  << "7. Allocate Lavizan Dorms\n"
                  << "8. Event history\n"
                  << "0. Exit\n";
        try {
            switch (readNumber("Choice: ")) {
                case 1: registerStudent(system); break;
                case 2: changeStatus(system); break;
                case 3: searchOrList(system); break;
                case 4: showSections(system); break;
                case 5: showReports(system); break;
                case 6: addDocument(system); break;
                case 7:
                    showDormitory(system.allocateDormitory(Gender::Male));
                    showDormitory(system.allocateDormitory(Gender::Female));
                    break;
                case 8:
                    if (system.getEventCount() == 0) std::cout << "No events yet.\n";
                    for (int i = 0; i < system.getEventCount(); ++i) {
                        std::cout << system.getEvent(i) << '\n';
                    }
                    break;
                case 0: std::cout << "Goodbye!\n"; return 0;
                default: std::cout << "Invalid option.\n";
            }
        } catch (const UniversityError& error) {
            if (std::cin) {
                std::cout << "Error: " << error.getMessage() << '\n';
            }
        }
    }
    return 0;
}
