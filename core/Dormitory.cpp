#include "Dormitory.h"
#include "InvalidInputError.h"
#include "OperationError.h"

Dormitory::Dormitory(const std::string& name) : name(name) {}
const std::string& Dormitory::getName() const { return name; }

void Dormitory::addApplicant(const Student& student) {
    if (applicantCount >= 110) throw OperationError("Applicant list is full.");
    applicants[applicantCount++] = &student;
}

void Dormitory::sortByRank() {
    for (int end = applicantCount - 1; end > 0; --end) {
        for (int i = 0; i < end; ++i) {
            if (*applicants[i + 1] < *applicants[i]) {
                const Student* temp = applicants[i];
                applicants[i] = applicants[i + 1];
                applicants[i + 1] = temp;
            }
        }
    }
}

int Dormitory::getAcceptedCount() const {
    return applicantCount < capacity ? applicantCount : capacity;
}

int Dormitory::getWaitlistCount() const { return applicantCount - getAcceptedCount(); }

const Student& Dormitory::getAccepted(int index) const {
    if (index < 0 || index >= getAcceptedCount()) throw InvalidInputError("Invalid accepted index.");
    return *applicants[index];
}

const Student& Dormitory::getWaitlisted(int index) const {
    if (index < 0 || index >= getWaitlistCount()) throw InvalidInputError("Invalid waitlist index.");
    return *applicants[getAcceptedCount() + index];
}
