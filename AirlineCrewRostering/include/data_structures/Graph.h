//By Serhat Yunusemre Kalpaklý
#include"LinkedList.h"
#include<iostream>
#include<string>
#include"json.hpp"
#include<fstream>





struct Port;//define at first  so we can use it in crew and flight
struct Flight;
struct Crew {
    // Data to be kept
    std::string id;
    std::string Role;
    std::string S_Pos;
    LinkedList<std::string> Qual;
    short Seniority;
    // Data to be kept and processed
    int M_Hour = 0;
    int D_Hour = 0;
    int R_Hour = 0;
    //to check if flight elligible
    int CD_Hour = 0;
    int CM_Hour = 0;
    std::string C_Pos;
    LinkedList<std::string> Path;
    LinkedList<Flight*> visited;
    LinkedList<std::pair<int, int>> Rested;
    // Constructor
};

struct Flight {
    std::string id;
    std::string P_From;
    std::string P_To;
    int T_From;
    int T_To;
    int TD_From;
    int TD_To;
    std::string Qual;
    bool hasPilot = false;
    short hostes = 0;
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
    int M_hours;
    int D_hours;
    int R_hours;
    void addHours(Crew*, Flight*);//TODO
    bool checkHours(Crew*, Flight*);//TODO
    void addRest(Crew*, Flight*);//TODO
    bool checkFlight();//TODO what does this means?
    void resetHours(Crew*, Flight*, int);

    bool initPort(nlohmann::json);
    bool initCrew(nlohmann::json);
    bool initFlight(nlohmann::json);
    bool initRegulations(nlohmann::json);
    int rankPath(LinkedList<std::string>);
    void cycle(Crew*, int, int&, LinkedList<std::string>&, LinkedList<Flight*>&);
public:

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
    bool checkQual(Crew*, std::string);
    bool checkRole(Crew*, Flight*);

};





