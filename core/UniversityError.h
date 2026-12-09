#ifndef UNIVERSITY_ERROR_H
#define UNIVERSITY_ERROR_H

#include <string>

class UniversityError {
private:
    std::string message;

public:
    explicit UniversityError(const std::string& text) : message(text) {}

    const std::string& getMessage() const {
        return message;
    }
};

#endif
