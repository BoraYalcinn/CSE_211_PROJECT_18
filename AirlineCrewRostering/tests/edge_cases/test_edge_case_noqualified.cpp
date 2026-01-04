#include <cassert>
#include <iostream>
#include "core/Graph.h"

bool test_edge_case_qualification() {
    try {
        Graph g("data/edge_case_noqualified.json",false);

        if (g.crew.getLength() != 1) {
            std::cerr << "[FAIL] test_edge_case_qualification: Crew list should contain 1 pilot\n";
            return false;
        }

        Crew* c = g.crew.retrieve(0);
        if (!c) {
            std::cerr << "[FAIL] test_edge_case_qualification: Crew pointer is null\n";
            return false;
        }

        if (g.flights.getLength() != 1) {
            std::cerr << "[FAIL] test_edge_case_qualification: Flight list should contain 1 flight\n";
            return false;
        }

        g.wrapperPath(c,false);

        if (c->Path.getLength() != 0) {
            std::cerr << "[FAIL] test_edge_case_qualification: Crew should not be assigned due to qualification mismatch\n";
            return false;
        }

        std::cout << "[PASS] test_edge_case_qualification\n";
        return true;

    } catch (const std::exception& e) {
        std::cerr << "[FAIL] test_edge_case_qualification: Exception - " << e.what() << "\n";
        return false;
    } catch (...) {
        std::cerr << "[FAIL] test_edge_case_qualification: Unknown exception\n";
        return false;
    }
}
