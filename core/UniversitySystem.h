#ifndef UNIVERSITY_SYSTEM_H
#define UNIVERSITY_SYSTEM_H

#include <string>
#include "Major.h"
#include "Student.h"

class UniversitySystem {
private:
    Major majors[3];
    Student students[100];
    int studentCount = 0;
    static int nextStudentNumber[3];
    int findStudentIndex(const std::string& nationalId) const;

public:
    UniversitySystem();
    int getStudentCount() const;
    void registerStudent(const std::string& nationalId,
                         const std::string& fullName, char gender,
                         const std::string& phone, int rank, int majorCode);
    std::string confirmStudent(const std::string& nationalId);
    void rejectStudent(const std::string& nationalId);
};

#endif
