
#include "Graph.h"
//Make this after finalizing design
using json = nlohmann::json;
Graph::Graph(std::string path) {
    std::ifstream file(path);
    json parsed;
    parsed = json::parse(file);
    bool e1 = initPort(parsed);
    bool e2 = initCrew(parsed);
    bool e3 = initFlight(parsed);
    if (e1)std::cout << "initialized ports" << std::endl;
    if (e2)std::cout << "initialized crew" << std::endl;
    if (e3)std::cout << "initialized Flights" << std::endl;
}

/*Graph::~Graph()
{
}*/

void Graph::addPort(std::string name)//todo
{
    Port* a = new Port(name);

    this->ports.pushBack(a);
}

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
    Port* from = new Port(flight["from"]);
    Port* to = new Port(flight["to"]);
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
//TODO : Flight is ok??. Lmitations. grade paths and chose best.
bool Graph::cycle(Crew* crew, int count)//write 0 in count when you want to call.
{
    /*looks into the current port, selects first suitable flight(for now assume all suitable),adds flight id  to crew.cycle
     does it repeteadly until finds cyle or time runs out(time inf for now).*/
    int index = -1;
    if (crew->S_Pos == crew->C_Pos)count++;
    if (count > 1) {
        return true;//go back
    }
    //std::cout<<"e1 count is "<<count<<std::endl;
    for (int i = 0; i < this->ports.getLength(); i++) {
        if (this->ports.retrieve(i)->name == crew->C_Pos) {
            index = i;
            break;
        }
    }
    //std::cout<<"e2 count is "<<count<<std::endl;
    if (index == -1) {
        return false;
    }
    for (int j = 0; j < this->ports.retrieve(index)->Flight_list.getLength(); j++) {
        if (this->ports.retrieve(index)->Flight_list.retrieve(j)->hostes == 0)//this->ports.retrieve(index)->Flight_list.retrieve(i) is suitable
        {
            // std::cout<<"e3";
            crew->Path.pushBack(this->ports.retrieve(index)->Flight_list.retrieve(j)->id);
            crew->C_Pos = this->ports.retrieve(index)->Flight_list.retrieve(j)->P_To;
            this->ports.retrieve(index)->Flight_list.retrieve(j)->hostes++;
            // std::cout<<"e4 ";
            if (cycle(crew, count) == true) return true;


            this->ports.retrieve(index)->Flight_list.retrieve(j)->hostes--;
            crew->C_Pos = this->ports.retrieve(index)->name;                  //Backtrack.
            crew->Path.remove(crew->Path.getLength() - 1);//where is pop back ????
        }

    }
    return false;
}

bool Graph::initPort(json parsed)
{
    /*
    TODO MAYBE
    */
    addPort("JFK");
    addPort("LAX");
    addPort("SFO");
    if (!this->ports.isEmpty())return true;
    return false;
}

bool Graph::initCrew(json parsed)//done??
{
    for (const auto& crew : parsed["crew"]) {
        addCrew(crew);
    }
    for (int i = 0; i < this->crew.getLength(); i++) {
        for (int j = 0; j < this->ports.getLength(); j++) {
            if (this->ports.retrieve(j)->name == this->crew.retrieve(i)->S_Pos) {
                this->ports.retrieve(j)->addCrew(this->crew.retrieve(i));
                break;
            }
        }


    }
    if (!this->crew.isEmpty())return true;
    return false;

}

bool Graph::initFlight(json parsed)//done??
{
    for (const auto& flight : parsed["flights"]) {
        addFlight(flight);
    }
    for (int i = 0; i < this->flights.getLength(); i++) {
        for (int j = 0; j < this->ports.getLength(); j++) {
            if (this->ports.retrieve(j)->name == this->flights.retrieve(i)->P_From) {
                this->ports.retrieve(j)->addFlight(this->flights.retrieve(i));
                break;
            }
        }
    }
    if (!this->flights.isEmpty())return true;
    return false;

}

int Graph::rankPath(LinkedList<std::string> path)//TODO: its gonna take the path give it a point from its conttents
{
    int point = 0;
    if (path.retrieve(0) == path.retrieve(path.getLength() - 1))point += 1000;//eðer cyclesa kesinlikle tercih edilecek.
    point += 300 / path.getLength();//longer the path less desireable it is .
    //Çalýþma saatinin dinleme saatine oranýnýn fazla olmasý istenir.
    return point;
}
