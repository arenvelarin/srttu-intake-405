#include "Section.h"
#include "InvalidInputError.h"
#include "OperationError.h"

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
        throw InvalidInputError("Invalid student index.");
    }
    return *students[index];
}

Section& Section::operator+=(const Student& student) {
    if (count >= 20) {
        throw OperationError("Section is full.");
    }
    students[count] = &student;
    ++count;
    return *this;
}
