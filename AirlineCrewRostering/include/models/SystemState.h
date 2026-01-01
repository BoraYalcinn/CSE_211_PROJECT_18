#ifndef SYSTEMSTATE_H
#define SYSTEMSTATE_H

#include "data_structures/DynamicArray.h"
#include "models/Port.h"
#include "models/Crew.h"
#include "models/Flight.h"

// SystemState: tüm programın güncel durumunu tutar
struct SystemState {
    DynamicArray<Crew*> crews;
    DynamicArray<Flight*> flights;
    DynamicArray<Port*> ports;


    ~SystemState() {
        for (int i = 0; i < crews.getSize(); i++) {
            delete crews[i];
        }
        for (int i = 0; i < flights.getSize(); i++) {
            delete flights[i];
        }
        for (int i = 0; i < ports.getSize(); i++) {
            delete ports[i];
        }
    }
};

#endif
