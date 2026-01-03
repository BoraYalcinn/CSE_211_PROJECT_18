//
// Created by Bora Yalçın on 1/4/2026.
//
#ifndef TEST_DYNAMIC_MAP_H
#define TEST_DYNAMIC_MAP_H

#include "data_structures/DynamicMap.h"
#include <cassert>
#include <iostream>

void test_dynamic_map() {
    std::cout << "=== Running DynamicMap tests ===" << std::endl;

    DynamicMap<std::string, int> map;

    // Test 1: isEmpty & getSize
    assert(map.isEmpty());
    assert(map.getSize() == 0);

    // Test 2: put & get
    map.put("a", 10);
    map.put("b", 20);
    assert(map.getSize() == 2);
    assert(*map.get("a") == 10);
    assert(*map.get("b") == 20);

    // Test 3: containsKey
    assert(map.containsKey("a") == true);
    assert(map.containsKey("c") == false);

    // Test 4: update existing key
    map.put("a", 100);
    assert(*map.get("a") == 100);

    // Test 5: remove
    assert(map.remove("b") == true);
    assert(map.getSize() == 1);
    assert(map.containsKey("b") == false);

    // Test 6: copy constructor
    DynamicMap<std::string, int> map2 = map;
    assert(map2.getSize() == 1);
    assert(*map2.get("a") == 100);

    std::cout << "[PASS] DynamicMap tests passed!" << std::endl;
}

#endif
