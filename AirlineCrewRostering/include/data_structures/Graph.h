//By Serhat Yunusemre Kalpaklý
#include"LinkedList.h"
#include<iostream>
#include<string>
#include"json.hpp"
#include<fstream>
#define MAX_QUAL 3




struct Port;//define at first  so we can use it in crew and flight
struct Flight;
struct Crew {
    // Data to be kept
    std::string id;
    std::string Role;
    std::string S_Pos;
    std::string Qual[MAX_QUAL];
    short Seniority;
    // Data to be kept and processed
    int M_Hour = 0;
    short D_Hour = 0;
    std::string C_Pos;
    LinkedList<std::string> Path;
    LinkedList<Flight*> visited;
    // Constructor
};

struct Flight {
    std::string id;
    std::string P_From;
    std::string P_To;
    std::string T_From;
    std::string T_To;
    std::string Qual;
    bool hasPilot = false;
    int hostes = 0;
    //Constructor
};

struct Port
{
    LinkedList<Crew*> Crew_list; //c1 a -> b -> c ,c2
    LinkedList<Flight*> Flight_list;//addd list . 1 pilot 
    std::string name;
    void addCrew(Crew* add) {
        Crew_list.pushBack(add);
    }
    void addFlight(Flight* add) {
        Flight_list.pushBack(add);
    }
    //Constructor
    Port(std::string Name) {
        name = Name;
    }
};


class Graph {
private:


    bool initPort(nlohmann::json);
    bool initCrew(nlohmann::json);
    bool initFlight(nlohmann::json);
    int rankPath(LinkedList<std::string>);

public:
    void cycle(Crew*, int, int&, LinkedList<std::string>&);//will make private when whole make path completes
    LinkedList<Port*> ports;//pre-define for now .
    LinkedList<Flight*> flights;
    LinkedList<Crew*> crew;
    // Destructor todo at the end
    Graph(std::string);
    // ~Graph();
    void addPort(std::string);
    void addCrew(nlohmann::json);
    void addFlight(nlohmann::json);
    void printCrew(LinkedList<Crew*>);
    void wrapperPath(Crew*);


};





