#ifndef INVALID_INPUT_ERROR_H
#define INVALID_INPUT_ERROR_H

#include "UniversityError.h"

class InvalidInputError : public UniversityError {
public:
    explicit InvalidInputError(const std::string& text);
};

#endif
