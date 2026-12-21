#ifndef NOT_FOUND_ERROR_H
#define NOT_FOUND_ERROR_H

#include "UniversityError.h"

class NotFoundError : public UniversityError {
public:
    explicit NotFoundError(const std::string& text);
};

#endif
