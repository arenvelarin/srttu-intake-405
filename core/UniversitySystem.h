#ifndef UNIVERSITY_SYSTEM_H
#define UNIVERSITY_SYSTEM_H

#include <string>
#include "DynamicList.h"
#include "Dormitory.h"
#include "Major.h"
#include "Section.h"
#include "Student.h"

struct MajorReport {
    int confirmedCount = 0;
    double averageRank = 0.0;
    int bestRank = 0;
};

class UniversitySystem {
private:
    DynamicList<Major> majors;
    DynamicList<Student*> students;
    DynamicList<std::string> events;
    void recordEvent(const std::string& event);
    static int nextStudentNumber[3];
    void storeStudent(const Student& student);
    void clearStudents();
    int findStudentIndex(const std::string& nationalId) const;

public:
    UniversitySystem();
    UniversitySystem(const UniversitySystem& other);
    UniversitySystem& operator=(const UniversitySystem& other);
    ~UniversitySystem();
    int getStudentCount() const;
    int getEventCount() const;
    const std::string& getEvent(int index) const;
    void registerStudent(const std::string& nationalId,
                         const std::string& fullName, char gender,
                         const std::string& phone, int rank, int majorCode,
                         bool wantsDorm = false);
    void addDocument(const std::string& nationalId, int type,
                     const std::string& cardNumber, double grade, int year);
    std::string confirmStudent(const std::string& nationalId);
    void rejectStudent(const std::string& nationalId);
    const Student& findStudent(const std::string& nationalId) const;
    const Student& getStudent(int index) const;
    MajorReport getMajorReport(int majorCode) const;
    int buildSections(int majorCode, Section (&sections)[5]) const;
    Dormitory allocateDormitory(Gender gender) const;
};

#endif
