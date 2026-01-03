#include <cassert>
#include <iostream>
#include "core/Graph.h"


bool test_edge_case_empty() {
    try {
        Graph g("data/edge_case_empty.json",false);

        if (g.crew.getLength() != 0) {
            std::cerr << "[FAIL] test_edge_case_empty: Crew list should be empty, got "
                      << g.crew.getLength() << "\n";
            return false;
        }

        if (g.flights.getLength() != 1) {
            std::cerr << "[FAIL] test_edge_case_empty: Flight list should contain 1 flight, got "
                      << g.flights.getLength() << "\n";
            return false;
        }

        std::cout << "[PASS] test_edge_case_empty\n";
        return true;

    } catch (const std::exception& e) {
        std::cerr << "[FAIL] test_edge_case_empty: Exception - " << e.what() << "\n";
        return false;
    } catch (...) {
        std::cerr << "[FAIL] test_edge_case_empty: Unknown exception\n";
        return false;
    }
}