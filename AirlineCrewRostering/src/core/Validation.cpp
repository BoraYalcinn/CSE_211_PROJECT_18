#include "core/Validation.h"
#include <iostream>
#include <unordered_set>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

Validation::Validation(std::string path) {
    std::ifstream file(path);
    json parsed = json::parse(file);
    bool e1 = initPort(parsed);
    bool e2 = initCrew(parsed);
    bool e3 = initFlight(parsed);
    bool e4 = initRegulations(parsed);
    if (e1) std::cout << "Initialized ports" << std::endl;
    if (e2) std::cout << "Initialized crew" << std::endl;
    if (e3) std::cout << "Initialized flights" << std::endl;
    if (e4) std::cout << "Initialized regulations" << std::endl;
}

void Validation::addPort(std::string name) {
    Port* a = new Port(name);
    this->ports.pushBack(a);
}

void Validation::addCrew(json CREW) {
    Crew* c = new Crew();
    c->id = CREW["id"];
    c->C_Pos = CREW["base"];
    c->S_Pos = CREW["base"];
    c->Role = CREW["role"];
    c->Seniority = CREW["seniority"];
    for (auto& q : CREW["qualifications"]) {
        c->Qual.pushBack(q);
    }
    crew.pushBack(c);
}

void Validation::addFlight(json flight) {
    Flight* f = new Flight();
    f->id = flight["id"];
    f->P_From = flight["from"];
    f->P_To = flight["to"];
    f->T_From = 60 * std::stoi(flight["depart"]["time"].get<std::string>().substr(0,2)) + std::stoi(flight["depart"]["time"].get<std::string>().substr(3,2));
    f->T_To   = 60 * std::stoi(flight["arrive"]["time"].get<std::string>().substr(0,2)) + std::stoi(flight["arrive"]["time"].get<std::string>().substr(3,2));
    f->TD_From = flight["depart"]["day"];
    f->TD_To   = flight["arrive"]["day"];
    f->Qual = flight["aircraft"];
    flights.pushBack(f);
}

void Validation::printCrew(LinkedList<Crew*> list) {
    for (int i = 0; i < list.getLength(); i++) {
        std::cout << list.retrieve(i)->id << std::endl;
    }
}

// Simplified cycle search
void Validation::cycle(Crew* crew, int count, int& maxScore, LinkedList<std::string>& bestPath, LinkedList<Flight*>& bestFlight) {



    int index = -1;
    if (crew->S_Pos == crew->C_Pos) count++;
    if (count > 1) {
        if (rankPath(crew->Path) > maxScore) {
            maxScore = rankPath(crew->Path);
            crew->Path.copy(bestPath);
            crew->visited.copy(bestFlight);
        }
        return;
    }

    for (int i = 0; i < ports.getLength(); i++)
        if (ports.retrieve(i)->name == crew->C_Pos) index = i;

    if (index == -1) return;
    Port* currentPort = ports.retrieve(index);

    for (int j = 0; j < currentPort->Flight_list.getLength(); j++) {
        Flight* f = currentPort->Flight_list.retrieve(j);

        std::cout << "Crew " << crew->id << " at " << crew->C_Pos << " checking flight " << f->id << "\n";

        if (!crew->visited.search(f) && checkRole(crew, f) && checkQual(crew, f->Qual) && checkHours(crew, f)) {
            crew->Path.pushBack(f->P_To);
            std::string prev = crew->C_Pos;
            crew->C_Pos = f->P_To;
            crew->visited.pushBack(f);
            addHours(crew, f);

            cycle(crew, count, maxScore, bestPath, bestFlight);

            crew->visited.remove(crew->visited.getLength() - 1);
            crew->C_Pos = prev;
            resetHours(crew, f);
            if (crew->Path.getLength() > 0)
                crew->Path.remove(crew->Path.getLength() - 1);
        }
    }
}

void Validation::addHours(Crew* crew, Flight* f) {
    int duration = (f->TD_From == f->TD_To) ? (f->T_To - f->T_From) : (24*60 - f->T_From + f->T_To);
    crew->D_Hour += duration;
    crew->M_Hour += duration;
    crew->CD_Hour = f->T_To;
    crew->CM_Hour = f->TD_To;
}

bool Validation::checkHours(Crew* crew, Flight* f) {
    int duration = (f->TD_From == f->TD_To) ? (f->T_To - f->T_From) : (24*60 - f->T_From + f->T_To);
    if (crew->D_Hour + duration > D_hours) return false;
    if (crew->M_Hour + duration > M_hours) return false;
    if (crew->CM_Hour > f->TD_From) return false;
    return true;
}

void Validation::resetHours(Crew* crew, Flight* f) {
    int duration = (f->TD_From == f->TD_To) ? (f->T_To - f->T_From) : (24*60 - f->T_From + f->T_To);
    crew->D_Hour -= duration;
    crew->M_Hour -= duration;
    crew->CD_Hour = (crew->Path.getLength() > 0) ? crew->CD_Hour : 0;
    crew->CM_Hour = (crew->Path.getLength() > 0) ? crew->CM_Hour : 0;
}
//
// bool Validation::initPort(json parsed) {
//     for (auto& p : parsed["ports"]) addPort(p);
//     return !ports.isEmpty();
// }
bool Validation::initPort(json parsed) {
    std::unordered_set<std::string> portNames;
    // crew base portları
    for (const auto& c : parsed["crew"]) portNames.insert(c["base"]);
    // flight portları
    for (const auto& f : parsed["flights"]) {
        portNames.insert(f["from"]);
        portNames.insert(f["to"]);
    }
    for (const auto& name : portNames) addPort(name);
    return !this->ports.isEmpty();
}


bool Validation::initCrew(json parsed) {
    for (auto& c : parsed["crew"]) addCrew(c);
    for (int i = 0; i < crew.getLength(); i++)
        for (int j = 0; j < ports.getLength(); j++)
            if (crew.retrieve(i)->S_Pos == ports.retrieve(j)->name) {
                ports.retrieve(j)->addCrew(crew.retrieve(i));
                crew.retrieve(i)->Path.pushBack(ports.retrieve(j)->name);
            }
    return !crew.isEmpty();
}

bool Validation::initFlight(json parsed) {
    for (auto& f : parsed["flights"]) addFlight(f);
    for (int i = 0; i < flights.getLength(); i++)
        for (int j = 0; j < ports.getLength(); j++)
            if (flights.retrieve(i)->P_From == ports.retrieve(j)->name)
                ports.retrieve(j)->addFlight(flights.retrieve(i));
    return !flights.isEmpty();
}

bool Validation::initRegulations(json parsed) {
    try {
        // Eğer JSON içeriği string olarak geliyorsa, stoi ile çevir
        if (parsed["regulations"]["max_flight_hours_monthly"].is_string())
            M_hours = 60 * std::stoi(parsed["regulations"]["max_flight_hours_monthly"].get<std::string>());
        else
            M_hours = 60 * parsed["regulations"]["max_flight_hours_monthly"].get<int>();

        if (parsed["regulations"]["max_duty_hours"].is_string())
            D_hours = 60 * std::stoi(parsed["regulations"]["max_duty_hours"].get<std::string>());
        else
            D_hours = 60 * parsed["regulations"]["max_duty_hours"].get<int>();

        if (parsed["regulations"]["min_rest_hours"].is_string())
            R_hours = 60 * std::stoi(parsed["regulations"]["min_rest_hours"].get<std::string>());
        else
            R_hours = 60 * parsed["regulations"]["min_rest_hours"].get<int>();
    }
    catch (const std::exception& e) {
        std::cerr << "Error parsing regulations: " << e.what() << std::endl;
        return false;
    }

    return true;
}


int Validation::rankPath(LinkedList<std::string> path) {
    if (path.getLength() == 0) return 0;
    int point = 300 / path.getLength();
    return point;
}


void Validation::wrapperPath(Crew* crew) {
    int maxScore = -1;
    int count = 0;
    LinkedList<std::string> bestPath;
    LinkedList<Flight*> bestFlights;
    cycle(crew, count, maxScore, bestPath, bestFlights);

    bestPath.copy(crew->Path);
    for (int i = 0; i < bestFlights.getLength(); i++)
        bestFlights.retrieve(i)->hostesCount++;

    for (int i = 0; i < crew->Path.getLength(); i++)
        std::cout << crew->Path.retrieve(i) << "->";
    std::cout << " best score for " << crew->id << " is: " << maxScore << std::endl;
}

bool Validation::checkQual(Crew* crew, std::string flight) {
    return crew->Qual.search(flight);
}

bool Validation::checkRole(Crew* crew, Flight* flight) {
    // sadece role uygunluğu kontrol et
    if (crew->Role == "pilot") return true;
    else return true; // attendant için de true
}


