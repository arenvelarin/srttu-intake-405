#include "NationalCard.h"
#include "Student.h"

NationalCard::NationalCard(const std::string& number) : number(number) {}

std::string NationalCard::getType() const { return "National Card"; }
std::string NationalCard::describe() const { return getType() + ": " + number; }
bool NationalCard::isValid(const Student& student) const { return number == student.getNationalId(); }
Document* NationalCard::clone() const { return new NationalCard(*this); }
