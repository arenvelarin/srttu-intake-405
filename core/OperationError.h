#ifndef OPERATION_ERROR_H
#define OPERATION_ERROR_H

#include "UniversityError.h"

class OperationError : public UniversityError {
public:
    explicit OperationError(const std::string& text);
};

#endif
