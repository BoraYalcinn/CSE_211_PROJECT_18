//
// Created by Bora Yalçın on 12/13/2025.
//

#include "data_structures/DynamicArray.h"
#include <algorithm>
#include <limits>
#include <stdexcept>

// ---------------------------------------------------------
// Constructors
// ---------------------------------------------------------
template <typename T>
DynamicArray<T> :: DynamicArray() : buffer(new T[DEFAULT_CAPACITY]),size(0) {}

template <typename T>
DynamicArray<T> :: DynamicArray(int capacity) :buffer(new T[capacity]), size(0),capacity(capacity) {}

// ---------------------------------------------------------
// Copy Constructor
// ---------------------------------------------------------
template <typename T>
DynamicArray<T>::DynamicArray(const DynamicArray& other)
    : buffer(new T[other.capacity]),
      size(other.size),
      capacity(other.capacity) {

    for (int i = 0; i < size; i++)
        buffer[i] = other.buffer[i];
}

// ---------------------------------------------------------
// Destructor
// ---------------------------------------------------------
template <typename T>
DynamicArray<T> :: ~DynamicArray() {
    delete[] buffer;
}

// ---------------------------------------------------------
// Get
// ---------------------------------------------------------
template <typename T>
T DynamicArray<T> :: get(int index) const{
    if (index < size && index >= 0)return buffer[index];
    throw std::out_of_range("index out of range");
}

// ---------------------------------------------------------
// Add
// ---------------------------------------------------------
template <typename T>
void DynamicArray<T> :: add(T element) {
    if (size == capacity)grow(size + 1);
    buffer[size] = element;
    size++;
}

// ---------------------------------------------------------
// CalculateNeedLength
// ---------------------------------------------------------
template <typename T>
int DynamicArray<T> :: calculateNeedLength(int oldCapacity,int minCapacity,int prefCapacity) const {
    int newCapacity = oldCapacity + std::max(minCapacity,prefCapacity);
    if (newCapacity > 0 && newCapacity <= std::numeric_limits<int>::max()) {
        return newCapacity;
    }else {
        newCapacity = minCapacity + oldCapacity;
        return newCapacity;
    }
}

// ---------------------------------------------------------
// Grow
// ---------------------------------------------------------
template <typename T>
T* DynamicArray<T> :: grow(int minCapacity) {
    int oldCapacity = this->capacity;
    int newCapacity = calculateNeedLength(oldCapacity,minCapacity-oldCapacity,oldCapacity >> 1);
    T* newBuffer = new T[newCapacity];
    for (int i = 0; i < size; i++) {
        newBuffer[i] = buffer[i];
    }
    delete[] buffer;
    this -> buffer = newBuffer;
    this -> capacity = newCapacity;
    return newBuffer;
}



