#ifndef STUDENT_H
#define STUDENT_H

#include <iosfwd>
#include <string>

enum class Gender { Male, Female };
enum class Status { Registered, Confirmed, Rejected };

class Student {
private:
    std::string nationalId;
    std::string fullName;
    Gender gender = Gender::Male;
    std::string phone;
    int rank = 0;
    int majorCode = 0;
    Status status = Status::Registered;
    std::string studentId;

public:
    const std::string& getNationalId() const;
    const std::string& getFullName() const;
    Gender getGender() const;
    const std::string& getPhone() const;
    int getRank() const;
    int getMajorCode() const;
    Status getStatus() const;
    const std::string& getStudentId() const;

    void setNationalId(const std::string& value);
    void setFullName(const std::string& value);
    void setGender(Gender value);
    void setPhone(const std::string& value);
    void setRank(int value);
    void setMajorCode(int value);
    void setStatus(Status value);
    void setStudentId(const std::string& value);

    bool operator==(const Student& other) const;
    bool operator<(const Student& other) const;
};

std::ostream& operator<<(std::ostream& out, const Student& student);

#endif
