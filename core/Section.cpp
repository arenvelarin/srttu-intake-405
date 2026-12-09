#include "Section.h"
#include "UniversityError.h"

void Section::setId(const std::string& value) {
    id = value;
}

const std::string& Section::getId() const {
    return id;
}

int Section::getCount() const {
    return count;
}

const Student& Section::getStudent(int index) const {
    if (index < 0 || index >= count) {
        throw UniversityError("Invalid student index.");
    }
    return students[index];
}

Section& Section::operator+=(const Student& student) {
    if (count >= 20) {
        throw UniversityError("Section is full.");
    }
    students[count] = student;
    ++count;
    return *this;
}
