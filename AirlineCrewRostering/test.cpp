#include "Graph.h"


int main() {
    //Ýnput al json input

    //Ýnitialize the graph with the given input.
    Graph airlineGraph("test.json");//("Path/to/file") init graph init port init crew init flight
    //  While (window.isOpen && date!=endOfTheMonth)
    airlineGraph.printCrew(airlineGraph.crew);
    std::cout << airlineGraph.ports.retrieve(0)->Crew_list.retrieve(0)->id << std::endl;
    std::cout << airlineGraph.ports.retrieve(0)->Flight_list.retrieve(0)->id << std::endl;
    if (airlineGraph.cycle(airlineGraph.crew.retrieve(0), 0)) {
        std::cout << "found cycle" << std::endl;
    }
    else std::cout << "failed to find cycle" << std::endl;

    for (int i = 0; i < airlineGraph.crew.retrieve(0)->cycle.getLength(); i++) {
        std::cout << airlineGraph.crew.retrieve(0)->cycle.retrieve(i) << std::endl;
    }
    // make path    will take the graph as parameter . find paths starting at the seniors. considers the path points and gives the best one.
    //series of rules while making the flight path ::it  pair shouldnt be less then 1 day and more than 4, should be keeping the time , it should check if flight can be assigned.
    //it should check if we can make a cycle and if we cant make a cycle than gives the best one including deadheading.
    //Output : Linked list of listed flight pairs. 

    // print path : will take linked lists and print the flight pairs. Output : void 

    //back to the start of the loop.

    //after loop finishes give an option to run it again with different datt.

    return 0;
}

/*
dfs  recursive crew -> port uçuþlar uygun , uygun ilkine girdi tekrardan çaðýr cycle bulana kadar listeye at .
flight boþ olursa fatal error deadheading ilk boþ crewlarý atýyacak.

for{parametre(crew)}flighta bak eþletir. devam et .
port->uçuþ-port->uçuþport->uçuþport->uçuþport->uçuþport->uçuþport->uçuþport->uçuþ

*/