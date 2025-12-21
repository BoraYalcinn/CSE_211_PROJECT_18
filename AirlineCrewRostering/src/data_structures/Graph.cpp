
#include "Graph.h"
//Make this after finalizing design
using json = nlohmann::json;
Graph::Graph(std::string path) {
    std::ifstream file(path);
    json parsed;
    parsed = json::parse(file);
    //bool e1=initPort(parsed);
    bool e2 = initCrew(parsed);
    bool e3 = initFlight(parsed);
    //if(!e1)std::cout<<"Couldnt initialize ports";
    if (e2)std::cout << "initialized crew" << std::endl;
    if (e3)std::cout << "initialized Flights" << std::endl;
}

/*Graph::~Graph()
{
}*/

/*void Graph::addPort()
{
}*/

void Graph::addCrew(nlohmann::json CREW)
{
    Crew* toBeAdded = new Crew();
    toBeAdded->id = CREW["id"];
    toBeAdded->C_Pos = CREW["base"];
    toBeAdded->S_Pos = CREW["base"];
    toBeAdded->Role = CREW["role"];
    toBeAdded->Seniority = CREW["seniority"];
    /*for(int i=0;i<3;i++){
        toBeAdded->Qual[i]=CREW["qualifications"][i];//not sure
    }*/
    this->crew.pushBack(toBeAdded);
}

void Graph::addFlight(nlohmann::json flight)
{
    Flight* toBeAdded = new Flight();
    toBeAdded->id = flight["id"];
    toBeAdded->P_From = flight["from"];
    toBeAdded->P_To = flight["to"];
    toBeAdded->T_From = flight["depart"];
    toBeAdded->T_To = flight["arrive"];
    toBeAdded->Qual = flight["aircraft"];
    this->flights.pushBack(toBeAdded);
}

void Graph::printCrew(LinkedList<Crew*> list)
{
    for (int i = 0; i < list.getLength(); i++) {
        std::cout << list.retrieve(i)->id << std::endl;
    }
}

/*bool Graph::initPort(json parsed)
{


    return false;
}*/

bool Graph::initCrew(json parsed)
{
    for (const auto& crew : parsed["crew"]) {
        addCrew(crew);
    }
    if (!this->crew.isEmpty())return true;
    return false;

}

bool Graph::initFlight(json parsed)
{
    for (const auto& flight : parsed["flights"]) {
        addFlight(flight);
    }
    if (!this->flights.isEmpty())return true;
    return false;

}
