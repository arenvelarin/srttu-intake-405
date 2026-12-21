#ifndef UNIVERSITY_ERROR_H
#define UNIVERSITY_ERROR_H

#include <string>

class UniversityError {
private:
    std::string message;

public:
    explicit UniversityError(const std::string& text);
    virtual ~UniversityError();
    const std::string& getMessage() const;
};

#endif
