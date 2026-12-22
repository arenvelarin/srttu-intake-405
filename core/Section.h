#ifndef SECTION_H
#define SECTION_H

#include <string>
#include "Student.h"

class Section {
private:
    std::string id;
    const Student* students[20] = {}; // Borrowed from UniversitySystem.
    int count = 0;

public:
    void setId(const std::string& value);
    const std::string& getId() const;
    int getCount() const;
    const Student& getStudent(int index) const;
    Section& operator+=(const Student& student);
};

#endif
