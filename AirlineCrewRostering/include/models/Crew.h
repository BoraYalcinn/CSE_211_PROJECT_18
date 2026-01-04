#ifndef CREW_H
#define CREW_H

#include "data_structures/LinkedList.h"

#include <string>

class Flight;

class Crew {
public:
    std::string id;
    std::string Role;
    std::string S_Pos;  // Starting position / base
    std::string C_Pos;  // Current position

    short Seniority;
    LinkedList<std::string> Qual;

    // Data to be kept and processed
    int M_Hour = 0;   // Monthly hours
    int D_Hour = 0;   // Daily hours
    int R_Hour = 0;   // Minimum rest hours
    int CD_Hour = 0;  // Current day's hour
    int CM_Hour = 0;  // Current month day

    LinkedList<std::string> Path;
    LinkedList<Flight*> visited;
    LinkedList<std::pair<int, int>> Rested;
    LinkedList<Flight*> assignedFlights;

    Crew() = default;
};

#endif
