#ifndef STUDENT_H
#define STUDENT_H

#include "Person.h"
#include <iosfwd>
#include <string>

enum class Gender { Male, Female };
enum class Status { Registered, Confirmed, Rejected };

class Student : public Person {
private:
    Gender gender = Gender::Male;
    int rank = 0;
    int majorCode = 0;
    Status status = Status::Registered;
    std::string studentId;

public:
    std::string getRole() const override;
    Gender getGender() const;
    int getRank() const;
    int getMajorCode() const;
    Status getStatus() const;
    const std::string& getStudentId() const;

    void setGender(Gender value);
    void setRank(int value);
    void setMajorCode(int value);
    void setStatus(Status value);
    void setStudentId(const std::string& value);

    bool operator==(const Student& other) const;
    bool operator<(const Student& other) const;
};

std::ostream& operator<<(std::ostream& out, const Student& student);

#endif
