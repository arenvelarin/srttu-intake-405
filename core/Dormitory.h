#ifndef DORMITORY_H
#define DORMITORY_H

#include <string>
#include "Student.h"
#include "DynamicList.h"

class Dormitory {
private:
    std::string name;
    static const int capacity = 20;
    DynamicList<const Student*> applicants;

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
