#include "Diploma.h"
#include <sstream>

Diploma::Diploma(double grade, int year) : grade(grade), year(year) {}

std::string Diploma::getType() const { return "Diploma"; }
std::string Diploma::describe() const {
    std::ostringstream text;
    text << getType() << ": grade " << grade << ", year " << year;
    return text.str();
}
bool Diploma::isValid(const Student&) const {
    return grade >= 12 && grade <= 20 && (year == 1404 || year == 1405);
}
Document* Diploma::clone() const { return new Diploma(*this); }
