//
// Created by Bora Yalçın on 1/3/2026.
//

// written by yours trully Serhat yunusemre Kalpaklý
#include "core/Graph.h"

#include <nlohmann/json.hpp>
#include <nlohmann/json_fwd.hpp>

using json = nlohmann::json;
Graph::Graph(std::string path) {
    std::ifstream file(path);
    json parsed;
    parsed = json::parse(file);
    bool e1 = initPort(parsed);
    bool e2 = initCrew(parsed);
    bool e3 = initFlight(parsed);
    bool e4 = initRegulations(parsed);
    if (e1)
        std::cout << "initialized ports" << std::endl;
    if (e2)
        std::cout << "initialized crew" << std::endl;
    if (e3)
        std::cout << "initialized Flights" << std::endl;
    if (e4)
        std::cout << "initialized Regulations" << std::endl;
}

// TEST İÇİN OVERLOAD
Graph::Graph(std::string path, bool verbose) {
    std::ifstream file(path);
    json parsed = json::parse(file);
    bool e1 = initPort(parsed);
    bool e2 = initCrew(parsed);
    bool e3 = initFlight(parsed);
    bool e4 = initRegulations(parsed);
    if (verbose) {
        if (e1)
            std::cout << "initialized ports\n";
        if (e2)
            std::cout << "initialized crew\n";
        if (e3)
            std::cout << "initialized Flights\n";
        if (e4)
            std::cout << "initialized Regulations\n";
    }
}

/*Graph::~Graph()
{
}*/

void Graph::addPort(std::string name) {
    Port* a = new Port(name);

    this->ports.pushBack(a);
}

void Graph::addCrew(nlohmann::json CREW) {
    Crew* toBeAdded = new Crew();
    toBeAdded->id = CREW["id"];
    toBeAdded->C_Pos = CREW["base"];
    toBeAdded->S_Pos = CREW["base"];
    toBeAdded->Role = CREW["role"];
    toBeAdded->Seniority = CREW["seniority"];
    for (int i = 0; i < CREW["qualifications"].size(); i++) {
        toBeAdded->Qual.pushBack(CREW["qualifications"][i]);
    }
    this->crew.pushBack(toBeAdded);
}

void Graph::addFlight(nlohmann::json flight) {
    Flight* toBeAdded = new Flight();

    // force initialization
    toBeAdded->hasPilot = false;
    toBeAdded->hostes = 0;

    // Port* from = new Port(flight["from"]);
    // Port* to = new Port(flight["to"]);
    std::string time_str1 = flight["depart"]["time"].get<std::string>();
    std::string time_str2 = flight["arrive"]["time"].get<std::string>();
    toBeAdded->id = flight["id"];
    toBeAdded->P_From = flight["from"];
    toBeAdded->P_To = flight["to"];
    toBeAdded->T_From = 60 * std::stoi(time_str1.substr(0, 2)) + std::stoi(time_str1.substr(3, 2));
    toBeAdded->T_To = 60 * std::stoi(time_str2.substr(0, 2)) + std::stoi(time_str2.substr(3, 2));
    toBeAdded->TD_From = flight["depart"]["day"];
    toBeAdded->TD_To = flight["arrive"]["day"];
    toBeAdded->Qual = flight["aircraft"];
    this->flights.pushBack(toBeAdded);
}

void Graph::printCrew(LinkedList<Crew*> list) {
    for (int i = 0; i < list.getLength(); i++) {
        std::cout << list.retrieve(i)->id << std::endl;
    }
}

// TODO :  Lmitations.
void Graph::cycle(Crew* crew, int count, int& maxScore, LinkedList<std::string>& bestPath,
                  LinkedList<Flight*>& bestFlight) {
    /*looks into the current port, selects first suitable flight(for now assume all suitable),adds
     flight id  to crew.cycle does it repeteadly until finds cyle or time runs out(time inf for
     now).*/
    int index = -1;
    if (crew->S_Pos == crew->C_Pos)
        count++;
    if (count > 1) {
        if (rankPath(crew->Path) > maxScore) {
            maxScore = rankPath(crew->Path);
            crew->Path.copy(bestPath);
            crew->visited.copy(bestFlight);
        }

        // first end point

        return;  // Cycle found  we return to previous function call. TODO make the last flight
                 // added to visit
    }
    // std::cout<<"e1 count is "<<count<<std::endl;
    for (int i = 0; i < this->ports.getLength(); i++) {
        if (this->ports.retrieve(i)->name == crew->C_Pos) {
            index = i;
            break;
        }
    }
    // std::cout<<"e2 count is "<<count<<std::endl;
    if (index == -1) {
        return;  // Dead end.
    }
    Port* currentPort = this->ports.retrieve(index);
    for (int j = 0; j < currentPort->Flight_list.getLength(); j++) {
        Flight* currentFlight = currentPort->Flight_list.retrieve(j);
        if (!crew->visited.search(currentFlight) && checkRole(crew, currentFlight) &&
            checkQual(crew, currentFlight->Qual) &&
            checkHours(crew,
                       currentFlight))  // List of problems AND CHECK THÝS HOSTES STUATÝON VÝSÝTLÝST
        {
            crew->Path.pushBack(currentFlight->P_To);
            std::string previousPos = crew->C_Pos;
            crew->C_Pos = currentFlight->P_To;
            crew->visited.pushBack(currentFlight);
            Flight* prevFlight = crew->visited.retrieve(crew->visited.getLength() - 1);
            // std::cout<<"e4 ";
            int prevDHour = crew->D_Hour;
            addHours(crew, currentFlight);

            cycle(crew, count, maxScore, bestPath, bestFlight);

            resetHours(crew, prevFlight, prevDHour);
            crew->visited.remove(crew->visited.getLength() - 1);
            crew->C_Pos = previousPos;  // Backtrack.

            if (crew->Path.getLength() > 0) {
                crew->Path.remove(crew->Path.getLength() - 1);
            }
        }
    }
}
// we do this and we do check and we do rest and we do rest check add rest into list at the end
// maybe use rested hours and recreate paths for them.
void Graph::addHours(Crew* crew, Flight* flight) {
    // rest saatini ekleyecek.
    if (flight->TD_From == flight->TD_To &&
        crew->CM_Hour == flight->TD_From) {  // aygý gün içineki bir uçuþ
        crew->D_Hour += flight->T_To - flight->T_From;
        crew->M_Hour += flight->T_To - flight->T_From;
    } else if (flight->TD_From < flight->TD_To && crew->CM_Hour == flight->TD_From) {
        crew->M_Hour += ((24 * 60 - flight->T_From) + (flight->T_To));
        crew->D_Hour = flight->T_To;  // gün bitti
    } else if (flight->TD_From == flight->TD_To &&
               crew->CM_Hour < flight->TD_From) {  // diðer güne kadar dinlenmiþ
        crew->D_Hour = flight->T_To - flight->T_From;
        crew->M_Hour += flight->T_To - flight->T_From;
    }
    crew->CD_Hour = flight->T_To;
    crew->CM_Hour = flight->TD_To;
    // std::cout << crew->CM_Hour << std::endl;
}

bool Graph::checkHours(Crew* crew, Flight* flight) {  // 24 hours done

    if (crew->CM_Hour > flight->TD_From ||
        crew->CM_Hour > flight->TD_To) {  // geçmiþten kalan bir uçuþ.
        return false;
    } else if (flight->TD_From == flight->TD_To &&
               crew->CM_Hour == flight->TD_From) {  // flight happens thorough same day
        if (crew->CD_Hour > flight->T_From)
            return false;
        if (crew->CM_Hour != flight->TD_From)
            return false;
        if ((crew->D_Hour + (flight->T_To - flight->T_From)) > this->D_hours)
            return false;
        if ((crew->M_Hour + (flight->T_To - flight->T_From)) > this->M_hours)
            return false;
        // rest TODO
    } else if (flight->TD_From < flight->TD_To &&
               crew->CM_Hour == flight->TD_From) {  // uçuþ bir günden diðerine.
        if (crew->CM_Hour != flight->TD_From)
            return false;
        if (crew->CD_Hour > flight->T_From)
            return false;
        if ((crew->D_Hour + (24 * 60 - flight->T_From)) > this->D_hours)
            return false;
        if ((crew->M_Hour + (24 * 60 - flight->T_From) + (flight->T_To)) > this->M_hours)
            return false;
        // rest
    } else if (flight->TD_From == flight->TD_To && crew->CM_Hour == flight->TD_From + 1) {
        if ((crew->M_Hour + (flight->T_To - flight->T_From)) > this->M_hours)
            return false;
        // rest
    }

    return true;
}

void Graph::resetHours(Crew* crew, Flight* flight, int prevDHour) {
    // rest saatini çýkaracak.
    if (flight->TD_From == flight->TD_To &&
        crew->CM_Hour == flight->TD_From) {  // aygý gün içineki bir uçuþ 8 12 16
        crew->D_Hour = prevDHour;
        crew->M_Hour -= flight->T_To - flight->T_From;
    } else if (flight->TD_From < flight->TD_To && crew->CM_Hour == flight->TD_From) {  // 16 18 1.30
        crew->M_Hour -= ((24 * 60 - flight->T_From) + (flight->T_To));
        crew->D_Hour = prevDHour;  // gün bitti
    } else if (flight->TD_From == flight->TD_To &&
               crew->CM_Hour < flight->TD_From) {  // diðer güne kadar dinlenmiþ 22 2 5
        crew->D_Hour = prevDHour;
        crew->M_Hour -= flight->T_To - flight->T_From;
    }
    crew->CD_Hour = flight->T_From;
    crew->CM_Hour = flight->TD_From;
}

bool Graph::initPort(json& parsed) {
    for (const auto& flight : parsed["flights"]) {
        std::string from = flight["from"];
        std::string to = flight["to"];

        bool fromExists = false;
        bool toExists = false;

        for (int i = 0; i < ports.getLength(); i++) {
            if (ports.retrieve(i)->name == from)
                fromExists = true;
            if (ports.retrieve(i)->name == to)
                toExists = true;
        }

        if (!fromExists)
            addPort(from);

        if (!toExists)
            addPort(to);
    }

    return !ports.isEmpty();
}

bool Graph::initCrew(json parsed) {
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
    if (!this->crew.isEmpty())
        return true;
    return false;
}

bool Graph::initFlight(json parsed) {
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
    if (!this->flights.isEmpty())
        return true;
    return false;
}

bool Graph::initRegulations(json parsed) {
    this->M_hours = parsed["regulations"]["max_flight_hours_monthly"];  // in minutes
    this->D_hours = parsed["regulations"]["max_duty_hours"];
    this->R_hours = parsed["regulations"]["min_rest_hours"];
    this->M_hours = this->M_hours * 60;
    this->D_hours = this->D_hours * 60;
    this->R_hours = this->R_hours * 60;
    return true;
}

int Graph::rankPath(LinkedList<std::string>
                        path)  // TODO: its gonna take the path give it a point from its conttents
{
    int point = 0;

    point += 300 / path.getLength();  // longer the path less desireable it is .
    // Çalýþma saatinin dinleme saatine oranýnýn fazla olmasý istenir.

    return point;
}

void Graph::wrapperPath(Crew* crew) {
    int maxScore = -1;
    int count = 0;
    LinkedList<std::string> bestPath;
    LinkedList<Flight*> bestFlights;

    cycle(crew, count, maxScore, bestPath, bestFlights);

    // 🔥 FALLBACK (attendant için)
    if (maxScore == -1 && crew->Role == "attendant") {
        // mevcut path’i koru (en az base)
        bestPath.copy(crew->Path);
        maxScore = 0;
    }

    bestPath.copy(crew->Path);

    for (int i = 0; i < bestFlights.getLength(); i++) {
        bestFlights.retrieve(i)->hostes++;
    }

    for (int i = 0; i < crew->Path.getLength(); i++) {
        std::cout << crew->Path.retrieve(i) << "->";
    }

    std::cout << "best score for " << crew->id << " is : " << maxScore << std::endl;
}

void Graph::wrapperPath(Crew* crew, bool verbose) {
    int maxScore = -1;
    int count = 0;
    LinkedList<std::string> bestPath;
    LinkedList<Flight*> bestFlights;

    cycle(crew, count, maxScore, bestPath, bestFlights);

    if (maxScore == -1 && crew->Role == "attendant") {
        bestPath.copy(crew->Path);
        maxScore = 0;
    }

    bestPath.copy(crew->Path);

    for (int i = 0; i < bestFlights.getLength(); i++)
        bestFlights.retrieve(i)->hostes++;

    if (verbose) {
        for (int i = 0; i < crew->Path.getLength(); i++)
            std::cout << crew->Path.retrieve(i) << "->";
        std::cout << "best score for " << crew->id << " is : " << maxScore << std::endl;
    }
}

bool Graph::checkQual(Crew* crew, std::string flight) {
    if (crew->Qual.search(flight))
        return true;
    return false;
}

bool Graph::checkRole(Crew* crew, Flight* flight) {
    if (crew->Role == "pilot") {
        if (flight->hasPilot == true)
            return false;
        return true;
    } else {
        return true;
    }
}