//
// Created by Bora Yalçın on 1/1/2026.
//
#include <iostream>

// Unit Test Prototipleri
void test_dynamic_array();
void test_dynamic_map();
void test_linked_list();

// Edge Case Test Prototipleri
bool test_edge_case_empty();
bool test_edge_case_qualification();
bool test_edge_case_overlap();

// Integration Test Prototipi
bool test_integration_default();

int main() {
    std::cout << "=== RUNNING TESTS ===\n";

    //Unit Tests
    test_dynamic_array();
    test_dynamic_map();
    test_linked_list();
    std::cout << "================\n";
    bool all_passed = true;

    all_passed &= test_edge_case_empty();
    all_passed &= test_edge_case_overlap();
    all_passed &= test_edge_case_qualification();
    all_passed &= test_integration_default();

    if (!all_passed) {
        std::cerr << "Some tests did not pass!\n";
        return 1;
    }

    std::cout << "All tests passed successfully!\n";
    return 0;
}
