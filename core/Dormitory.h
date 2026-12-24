#ifndef DORMITORY_H
#define DORMITORY_H

#include <string>
#include "Student.h"

class Dormitory {
private:
    std::string name;
    static const int capacity = 20;
    // There are at most 40 + 40 + 30 confirmed students in all majors.
    const Student* applicants[110] = {}; // Not owned by this class.
    int applicantCount = 0;

public:
    explicit Dormitory(const std::string& name);
    const std::string& getName() const;
    void addApplicant(const Student& student);
    void sortByRank();
    int getAcceptedCount() const;
    int getWaitlistCount() const;
    const Student& getAccepted(int index) const;
    const Student& getWaitlisted(int index) const;
};

#endif
