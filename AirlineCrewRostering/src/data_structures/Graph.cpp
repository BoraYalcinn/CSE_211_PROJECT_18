
#include "Graph.h"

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

// TODO : Flight is ok??. Lmitations. grade paths and chose best.
void Graph::cycle(Crew* crew, int count, int& maxScore, LinkedList<std::string>& bestPath)//write 0 in count when you want to call. TODO:wrapper func at the end.
{
    /*looks into the current port, selects first suitable flight(for now assume all suitable),adds flight id  to crew.cycle
     does it repeteadly until finds cyle or time runs out(time inf for now).*/
    int index = -1;
    if (crew->S_Pos == crew->C_Pos)count++;
    if (count > 1) {
        if (rankPath(crew->Path) > maxScore) {
            maxScore = rankPath(crew->Path);
        }
        // 1. Clear the old "bestPath" completely
        while (bestPath.getLength() > 0) {
            bestPath.remove(0);
        }

        // 2. Copy every element from crew->Path to bestPath
        for (int k = 0; k < crew->Path.getLength(); k++) {
            bestPath.pushBack(crew->Path.retrieve(k));
        }
        std::cout << "Max score is: " << maxScore << std::endl;//first end point
        for (int i = 0; i < bestPath.getLength(); i++)std::cout << bestPath.retrieve(i) << std::endl;
        return;//Cycle found  we return to previous function call. TODO make the last flight added to visit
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
        return; //Dead end.
    }
    Port* currentPort = this->ports.retrieve(index);
    for (int j = 0; j < currentPort->Flight_list.getLength(); j++) {
        Flight* currentFlight = currentPort->Flight_list.retrieve(j);
        if (currentFlight->hostes == 0)//this->ports.retrieve(index)->Flight_list.retrieve(i) is suitable
        {
            // std::cout<<"e3";
            crew->Path.pushBack(currentFlight->P_To);
            std::string previousPos = crew->C_Pos;
            crew->C_Pos = currentFlight->P_To;
            currentFlight->hostes++;
            // std::cout<<"e4 ";
            cycle(crew, count, maxScore, bestPath);

            //second dead end?

            currentFlight->hostes--;

            crew->C_Pos = previousPos;                  //Backtrack.

            if (crew->Path.getLength() > 0) {
                crew->Path.remove(crew->Path.getLength() - 1);
            }



        }

    }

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

bool Graph::initCrew(json parsed)
{
    for (const auto& crew : parsed["crew"]) {
        addCrew(crew);
    }
    for (int i = 0; i < this->crew.getLength(); i++) {
        for (int j = 0; j < this->ports.getLength(); j++) {
            if (this->ports.retrieve(j)->name == this->crew.retrieve(i)->S_Pos) {
                this->ports.retrieve(j)->addCrew(this->crew.retrieve(i));
                this->crew.retrieve(i)->Path.pushBack(this->ports.retrieve(j)->name);
                break;
            }

        }


    }
    if (!this->crew.isEmpty())return true;
    return false;

}

bool Graph::initFlight(json parsed)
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
    if (path.getLength() == 1)point -= 10000;//if it is just the starting point its not a path lil bro
    return point;
}

void Graph::wrapperPath(Crew* crew)
{
    int maxScore = -1;
    int count = 0;
    LinkedList<std::string> bestPath;
    cycle(crew, count, maxScore, bestPath);
}