#ifndef DYNAMICARRAY_H
#define DYNAMICARRAY_H

#include <algorithm>
#include <limits>
#include <stdexcept>

template <typename T>
class DynamicArray {
private:
    static constexpr int DEFAULT_CAPACITY = 10;

    T* buffer;
    int size;
    int capacity;

    int calculateNeedLength(int oldCapacity, int minCapacity, int prefCapacity) const {
        int newCapacity = oldCapacity + std::max(minCapacity, prefCapacity);
        if (newCapacity > 0 && newCapacity <= std::numeric_limits<int>::max())
            return newCapacity;
        return oldCapacity + minCapacity;
    }

    void grow(int minCapacity) {
        int oldCapacity = capacity;
        int newCapacity = calculateNeedLength(oldCapacity,
                                              minCapacity - oldCapacity,
                                              oldCapacity >> 1);

        T* newBuffer = new T[newCapacity];
        for (int i = 0; i < size; i++)
            newBuffer[i] = buffer[i];

        delete[] buffer;
        buffer = newBuffer;
        capacity = newCapacity;
    }

public:
    DynamicArray()
        : buffer(new T[DEFAULT_CAPACITY]), size(0), capacity(DEFAULT_CAPACITY) {}

    DynamicArray(int cap)
        : buffer(new T[cap]), size(0), capacity(cap) {}

    DynamicArray(const DynamicArray& other)
        : buffer(new T[other.capacity]),
          size(other.size),
          capacity(other.capacity) {
        for (int i = 0; i < size; i++)
            buffer[i] = other.buffer[i];
    }

    ~DynamicArray() {
        delete[] buffer;
    }

    void add(const T& element) {
        if (size == capacity)
            grow(size + 1);
        buffer[size++] = element;
    }

    T& operator[](int index) {
        return buffer[index];
    }

    const T& operator[](int index) const {
        return buffer[index];
    }

    bool search(const T& value) {
        for (int i= 0; i < size;i++) {
            if (buffer[i] == value)return true;
        }
        return false;
    }

    T get(int index) const {
        if (index < 0 || index >= size)
            throw std::out_of_range("index out of range");
        return buffer[index];
    }

    int getSize() const { return size; }
};

#endif
