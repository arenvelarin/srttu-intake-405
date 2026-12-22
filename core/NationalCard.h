#ifndef NATIONAL_CARD_H
#define NATIONAL_CARD_H

#include "Document.h"

class NationalCard : public Document {
private:
    std::string number;

public:
    explicit NationalCard(const std::string& number);
    std::string getType() const override;
    std::string describe() const override;
    bool isValid(const Student& student) const override;
    Document* clone() const override;
};

#endif
