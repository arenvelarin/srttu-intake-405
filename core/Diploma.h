#ifndef DIPLOMA_H
#define DIPLOMA_H

#include "Document.h"

class Diploma : public Document {
private:
    double grade;
    int year;

public:
    Diploma(double grade, int year);
    std::string getType() const override;
    std::string describe() const override;
    bool isValid(const Student& student) const override;
    Document* clone() const override;
};

#endif
