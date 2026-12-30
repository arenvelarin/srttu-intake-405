#include "Dormitory.h"
#include "InvalidInputError.h"
#include "SimpleSort.h"

Dormitory::Dormitory(const std::string& name) : name(name) {}
const std::string& Dormitory::getName() const { return name; }

void Dormitory::addApplicant(const Student& student) {
    applicants.add(&student);
}

void Dormitory::sortByRank() {
    simpleSort(applicants);
}

int Dormitory::getAcceptedCount() const {
    return applicants.getSize() < capacity ? applicants.getSize() : capacity;
}

int Dormitory::getWaitlistCount() const { return applicants.getSize() - getAcceptedCount(); }

const Student& Dormitory::getAccepted(int index) const {
    if (index < 0 || index >= getAcceptedCount()) throw InvalidInputError("Invalid accepted index.");
    return *applicants[index];
}

const Student& Dormitory::getWaitlisted(int index) const {
    if (index < 0 || index >= getWaitlistCount()) throw InvalidInputError("Invalid waitlist index.");
    return *applicants[getAcceptedCount() + index];
}
