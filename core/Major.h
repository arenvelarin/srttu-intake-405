#ifndef MAJOR_H
#define MAJOR_H

#include <string>

class Major {
private:
    int code = 0;
    std::string name;
    int capacity = 0;

public:
    Major() = default;
    Major(int code, const std::string& name, int capacity);

    int getCode() const;
    const std::string& getName() const;
    int getCapacity() const;
};

#endif
