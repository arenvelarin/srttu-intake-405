#include "UniversityError.h"

UniversityError::UniversityError(const std::string& text) : message(text) {}
UniversityError::~UniversityError() = default;
const std::string& UniversityError::getMessage() const { return message; }
