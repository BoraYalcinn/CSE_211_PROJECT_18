#ifndef VALIDATION_H
#define VALIDATION_H

#include <nlohmann/json_fwd.hpp>
#include "models/Crew.h"
#include "models/Flight.h"
#include "models/Port.h"
#include <fstream>
#include "data_structures/LinkedList.h"

class Validation {
private:
    int M_hours; // max monthly flight hours (minutes)
    int D_hours; // max daily flight hours (minutes)
    int R_hours; // min rest hours (minutes)

    void addHours(Crew*, Flight*);
    bool checkHours(Crew*, Flight*);
    void resetHours(Crew*, Flight*);

    bool initPort(nlohmann::json);
    bool initCrew(nlohmann::json);
    bool initFlight(nlohmann::json);
    bool initRegulations(nlohmann::json);

    int rankPath(LinkedList<std::string>);
    void cycle(Crew*,int ,int&, LinkedList<std::string>&, LinkedList<Flight*>&);

public:
    LinkedList<Port*> ports;
    LinkedList<Flight*> flights;
    LinkedList<Crew*> crew;

    Validation(std::string path);

    void addPort(std::string);
    void addCrew(nlohmann::json);
    void addFlight(nlohmann::json);
    void printCrew(LinkedList<Crew*>);
    void wrapperPath(Crew*);
    bool checkQual(Crew*, std::string);
    bool checkRole(Crew*, Flight*);
};

#endif
