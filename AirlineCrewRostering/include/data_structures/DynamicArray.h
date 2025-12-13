//
// Created by Bora Yalçın on 12/13/2025.
//

#ifndef CSE_211_PROJECT_18_DYNAMICARRAY_H
#define CSE_211_PROJECT_18_DYNAMICARRAY_H



template <typename T>
class DynamicArray {
private:
    static constexpr int DEFAULT_CAPACITY = 10;

    T* buffer;
    int size ;
    int capacity = DEFAULT_CAPACITY;

    T* grow(int minCapacity);
    int calculateNeedLength(int oldCapacity,int minCapacity,int prefCapacity) const;


public:
    DynamicArray();
    DynamicArray(int capacity);
    DynamicArray(const DynamicArray& other);
    ~DynamicArray();

    void add(T element);
    T get(int index) const;

};

#endif //CSE_211_PROJECT_18_DYNAMICARRAY_H