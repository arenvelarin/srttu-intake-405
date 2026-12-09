#include "Major.h"

Major::Major(int code, const std::string& name, int capacity)
    : code(code), name(name), capacity(capacity) {}

int Major::getCode() const { return code; }
const std::string& Major::getName() const { return name; }
int Major::getCapacity() const { return capacity; }
