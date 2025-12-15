#include<Graph.h>
Graph::~Graph() {
    // clean up dynamically allocated ports
    for (Port* p : ports) {
        delete p;
    }
    // clean up dynamically allocated flights
    for (Flight* f : flights) {
        delete f;
    }
}

Port* Graph::createPort(std::string name) {
    Port* newPort = new Port(name);
    ports.push_back(newPort);
    return newPort;
}

void Graph::createFlight(Port* from, Port* to, std::string timeFrom, std::string timeTo, std::string requiredQual) {
    if (!from || !to) return; // Safety check

    Flight* newFlight = new Flight(from, to, timeFrom, timeTo, requiredQual);
    flights.push_back(newFlight);
}

Port* Graph::getPort(std::string name) {
    for (Port* p : ports) {
        if (p->Name == name) {
            return p;
        }
    }
    return nullptr;
}