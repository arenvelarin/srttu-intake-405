#ifndef DYNAMIC_LIST_H
#define DYNAMIC_LIST_H

#include "InvalidInputError.h"

template <typename T>
class DynamicList {
    int size;
    int capacity;
    T* data;

    void checkIndex(int index) const {
        if (index < 0 || index >= size) {
            throw InvalidInputError("List index out of range.");
        }
    }

    T* copyItems(int newCapacity) const {
        T* items = new T[newCapacity]();
        try {
            for (int i = 0; i < size; ++i) {
                items[i] = data[i];
            }
        } catch (...) {
            delete[] items;
            throw;
        }
        return items;
    }

public:
    DynamicList() : size(0), capacity(4), data(new T[capacity]()) {}

    DynamicList(const DynamicList& other)
        : size(other.size), capacity(other.capacity), data(other.copyItems(capacity)) {}

    DynamicList& operator=(const DynamicList& other) {
        if (this != &other) {
            T* items = other.copyItems(other.capacity);
            delete[] data;
            data = items;
            size = other.size;
            capacity = other.capacity;
        }
        return *this;
    }

    ~DynamicList() {
        delete[] data;
    }

    void add(const T& item) {
        if (size == capacity) {
            int newCapacity = capacity * 2;
            T* items = copyItems(newCapacity);
            try {
                items[size] = item;
            } catch (...) {
                delete[] items;
                throw;
            }
            delete[] data;
            data = items;
            capacity = newCapacity;
        } else {
            data[size] = item;
        }
        ++size;
    }

    void removeAt(int index) {
        checkIndex(index);
        for (int i = index; i < size - 1; ++i) {
            data[i] = data[i + 1];
        }
        data[size - 1] = T();
        --size;
    }

    void clear() {
        while (size > 0) {
            data[size - 1] = T();
            --size;
        }
    }

    void swapWith(DynamicList& other) {
        int oldSize = size;
        int oldCapacity = capacity;
        T* oldData = data;
        size = other.size;
        capacity = other.capacity;
        data = other.data;
        other.size = oldSize;
        other.capacity = oldCapacity;
        other.data = oldData;
    }

    int getSize() const { return size; }

    T& operator[](int index) {
        checkIndex(index);
        return data[index];
    }

    const T& operator[](int index) const {
        checkIndex(index);
        return data[index];
    }
};

#endif
