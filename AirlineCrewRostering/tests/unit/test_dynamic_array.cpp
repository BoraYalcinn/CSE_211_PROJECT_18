//
// Created by Bora Yalçın on 1/4/2026.
//
// test_dynamic_array.h
#ifndef TEST_DYNAMIC_ARRAY_H
#define TEST_DYNAMIC_ARRAY_H

#include "data_structures/DynamicArray.h"
#include <cassert>
#include <iostream>

void test_dynamic_array() {
    std::cout << "=== Running DynamicArray tests ===" << std::endl;

    // Test 1: Add & getSize
    DynamicArray<int> arr;
    assert(arr.getSize() == 0);
    arr.add(10);
    arr.add(20);
    arr.add(30);
    assert(arr.getSize() == 3);

    // Test 2: Access via operator[]
    assert(arr[0] == 10);
    assert(arr[1] == 20);
    assert(arr[2] == 30);

    // Test 3: Access via get()
    assert(arr.get(0) == 10);
    assert(arr.get(1) == 20);
    assert(arr.get(2) == 30);

    // Test 4: search() method
    assert(arr.search(10) == true);
    assert(arr.search(20) == true);
    assert(arr.search(40) == false);

    // Test 5: Copy constructor
    DynamicArray<int> arr2 = arr;
    assert(arr2.getSize() == 3);
    assert(arr2[0] == 10);
    assert(arr2[1] == 20);
    assert(arr2[2] == 30);

    // Test 6: Automatic grow
    DynamicArray<int> arr3(2); // initial capacity 2
    arr3.add(1);
    arr3.add(2);
    arr3.add(3); // should trigger grow
    arr3.add(4);
    assert(arr3.getSize() == 4);
    assert(arr3[3] == 4);

    // Test 7: get() out_of_range throws
    bool exceptionThrown = false;
    try {
        arr.get(10);
    } catch (const std::out_of_range&) {
        exceptionThrown = true;
    }
    assert(exceptionThrown);

    std::cout << "[PASS] DynamicArray tests passed!" << std::endl;
}

#endif
