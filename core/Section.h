#ifndef SECTION_H
#define SECTION_H

#include <string>
#include "Student.h"
#include "DynamicList.h"

class Section {
private:
    std::string id;
    DynamicList<const Student*> students;

public:
    void setId(const std::string& value);
    const std::string& getId() const;
    int getCount() const;
    const Student& getStudent(int index) const;
    Section& operator+=(const Student& student);
};

#endif
