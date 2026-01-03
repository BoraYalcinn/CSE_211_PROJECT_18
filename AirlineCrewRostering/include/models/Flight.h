#ifndef FLIGHT_H
#define FLIGHT_H

#include <string>

class Flight {
public:
    std::string id;
    std::string P_From;
    std::string P_To;

    int T_From;   // departure time in minutes
    int T_To;     // arrival time in minutes
    int TD_From;  // departure day
    int TD_To;    // arrival day

    std::string Qual;

    bool hasPilot = false;
    int hostesCount = 0;
    short hostes = 0;

    Flight() = default;
};

#endif
