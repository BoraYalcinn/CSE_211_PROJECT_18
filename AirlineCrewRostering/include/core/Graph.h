//
// Created by Bora Yalçın on 1/3/2026.
//

#ifndef CSE211_PROJECT_GRAPH_H
#define CSE211_PROJECT_GRAPH_H

#include "../data_structures/LinkedList.h"
#include "models/Crew.h"
#include "models/Flight.h"
#include "models/Port.h"
#include "nlohmann/json.hpp"

#include <fstream>
#include <iostream>
#include <string>

#pragma once
#include <iostream>
#include <sstream>
#include <string>

class Graph {
private:
    int M_hours;
    int D_hours;
    int R_hours;
    void addHours(Crew*, Flight*);    // TODO
    bool checkHours(Crew*, Flight*);  // TODO
    void addRest(Crew*, Flight*);     // TODO
    bool checkFlight();               // TODO what does this means?
    void resetHours(Crew*, Flight*, int);

    bool initPort(nlohmann::json&);
    bool initCrew(nlohmann::json);
    bool initFlight(nlohmann::json);
    bool initRegulations(nlohmann::json);
    int rankPath(LinkedList<std::string>);
    void cycle(Crew*, int, int&, LinkedList<std::string>&, LinkedList<Flight*>&);

public:
    LinkedList<Port*> ports;  // pre-define for now .
    LinkedList<Flight*> flights;
    LinkedList<Crew*> crew;
    // Destructor todo at the end

    // CONSTRUCTORS ONE OF THEM IS FOR TEST (COUT LARI SUSTURMAK İÇİN)
    Graph(std::string);
    Graph(std::string path, bool verbose);

    // ~Graph();
    void addPort(std::string);
    void addCrew(nlohmann::json);
    void addFlight(nlohmann::json);
    void printCrew(LinkedList<Crew*>);

    void wrapperPath(Crew*);
    void wrapperPath(Crew* crew, bool verbose);

    bool checkQual(Crew*, std::string);
    bool checkRole(Crew*, Flight*);
};

#endif  // CSE211_PROJECT_GRAPH_H