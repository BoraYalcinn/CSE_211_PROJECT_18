#include <cassert>
#include <iostream>
#include "core/Graph.h"


bool test_edge_case_overlap() {
    try {
        // Test JSON dosyası
        Graph g("data/edge_case_overlap.json",false);

        if (g.crew.getLength() != 1) {
            std::cerr << "[FAIL] test_edge_case_overlap: Crew list should contain 1 pilot\n";
            return false;
        }

        Crew* c = g.crew.retrieve(0);
        if (!c) {
            std::cerr << "[FAIL] test_edge_case_overlap: Crew pointer is null\n";
            return false;
        }

        if (g.flights.getLength() != 2) {
            std::cerr << "[FAIL] test_edge_case_overlap: Flight list should contain 2 flights\n";
            return false;
        }

        // Algoritmayı çalıştır
        g.wrapperPath(c,false);

        // Path’te **overlap flight olmadığını** kontrol et
        bool hasOverlap = false;
        for (int i = 0; i < c->visited.getLength() - 1; i++) {
            Flight* f1 = c->visited.retrieve(i);
            Flight* f2 = c->visited.retrieve(i + 1);

            int f1_start = f1->TD_From * 24 * 60 + f1->T_From;
            int f1_end   = f1->TD_To   * 24 * 60 + f1->T_To;
            int f2_start = f2->TD_From * 24 * 60 + f2->T_From;

            if (f1_end > f2_start) {
                hasOverlap = true;
                break;
            }
        }

        if (hasOverlap) {
            std::cerr << "[FAIL] test_edge_case_overlap: Crew path contains overlapping flights (WRONG)\n";
            return false;
        }

        std::cout << "[PASS] test_edge_case_overlap: Overlap correctly avoided\n";
        return true;

    } catch (const std::exception& e) {
        std::cerr << "[FAIL] test_edge_case_overlap: Exception - " << e.what() << "\n";
        return false;
    } catch (...) {
        std::cerr << "[FAIL] test_edge_case_overlap: Unknown exception\n";
        return false;
    }
}
