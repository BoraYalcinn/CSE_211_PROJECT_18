//
// Created by Bora Yalçın on 1/4/2026.
//
#ifndef TEST_LINKED_LIST_H
#define TEST_LINKED_LIST_H

#include "data_structures/LinkedList.h"
#include <cassert>
#include <iostream>

void test_linked_list() {
    std::cout << "=== Running LinkedList tests ===" << std::endl;

    LinkedList<int> list;

    // Test 1: isEmpty & getLength
    assert(list.isEmpty());
    assert(list.getLength() == 0);

    // Test 2: pushFront & pushBack
    list.pushFront(10); // 10
    list.pushBack(20);  // 10->20
    list.pushFront(5);  // 5->10->20
    assert(list.getLength() == 3);
    assert(list.retrieve(0) == 5);
    assert(list.retrieve(1) == 10);
    assert(list.retrieve(2) == 20);

    // Test 3: insert
    list.insert(1, 7); // 5->7->10->20
    assert(list.getLength() == 4);
    assert(list.retrieve(1) == 7);

    // Test 4: remove
    list.remove(1); // 5->10->20
    assert(list.getLength() == 3);
    assert(list.retrieve(1) == 10);

    // Test 5: search
    assert(list.search(10) == true);
    assert(list.search(100) == false);

    // Test 6: copy constructor
    LinkedList<int> copyList(list);
    assert(copyList.getLength() == 3);
    assert(copyList.retrieve(0) == 5);
    assert(copyList.retrieve(1) == 10);
    assert(copyList.retrieve(2) == 20);

    // Test 7: assignment operator
    LinkedList<int> assignList;
    assignList = list;
    assert(assignList.getLength() == 3);
    assert(assignList.retrieve(0) == 5);
    assert(assignList.retrieve(1) == 10);
    assert(assignList.retrieve(2) == 20);

    // Test 8: copy method
    LinkedList<int> anotherList;
    list.copy(anotherList);
    assert(anotherList.getLength() == list.getLength());
    assert(anotherList.retrieve(1) == list.retrieve(1));

    std::cout << "[PASS] LinkedList tests passed!" << std::endl;
}

#endif
