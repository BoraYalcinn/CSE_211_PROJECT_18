#pragma once
#include <string>
#include "data_structures/LinkedList.h"
#include "Crew.h"
#include "Flight.h"

class Port {
public:
    LinkedList<Crew*> Crew_list;
    LinkedList<Flight*> Flight_list;
    std::string name;

    Port(std::string Name) {
        name = Name;
    }

    void addCrew(Crew* add) {
        Crew_list.pushBack(add);
    }

    void addFlight(Flight* add) {
        Flight_list.pushBack(add);
    }
};
