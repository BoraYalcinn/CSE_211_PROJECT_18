//
// Created by Bora Yalçın on 1/4/2026.
//

#include <cassert>
#include "core/Graph.h"

bool test_integration_default() {
    try {
        Graph g("data/integration_default.json",false);

        if (g.crew.getLength() != 3) {
            std::cerr << "[FAIL] test_integration_default: Crew list should contain 3 crew members\n";
            return false;
        }

        if (g.flights.getLength() != 3) {
            std::cerr << "[FAIL] test_integration_default: Flight list should contain 3 flights\n";
            return false;
        }

        for (int i = 0; i < g.crew.getLength(); i++) {
            Crew* c = g.crew.retrieve(i);
            if (!c) {
                std::cerr << "[FAIL] test_integration_default: Crew pointer is null at index " << i << "\n";
                return false;
            }

            g.wrapperPath(c,false);

            if (c->Path.getLength() < 0) {
                std::cerr << "[FAIL] test_integration_default: Crew " << c->id
                          << " has invalid path length " << c->Path.getLength() << "\n";
                return false;
            }

            if (c->visited.getLength() > g.flights.getLength()) {
                std::cerr << "[FAIL] test_integration_default: Crew " << c->id
                          << " visited flights exceed total flights\n";
                return false;
            }
        }

        std::cout << "[PASS] test_integration_default\n";
        return true;

    } catch (const std::exception& e) {
        std::cerr << "[FAIL] test_integration_default: Exception - " << e.what() << "\n";
        return false;
    } catch (...) {
        std::cerr << "[FAIL] test_integration_default: Unknown exception\n";
        return false;
    }
}