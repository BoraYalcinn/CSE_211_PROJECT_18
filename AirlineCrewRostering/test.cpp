#include "Graph.h"


int main() {
    std::string path;
    char exit = 'r';
    while (exit == 'r' || exit == 'R') {
        std::cout << "Welcome to the airport crew managment app please enter the path of your file: " << std::endl;
        //Ýnput al json input
        std::cin >> path;
        //Ýnitialize the graph with the given input.
        Graph airlineGraph(path);//("Path/to/file") init graph init port init crew init flight
        //  While (date!=endOfTheMonth)


        airlineGraph.wrapperPath(airlineGraph.crew.retrieve(0));
        // make path    will take the graph as parameter . find paths starting at the seniors. considers the path points and gives the best one.
        //series of rules while making the flight path ::it  pair shouldnt be less then 1 day and more than 4, should be keeping the time , it should check if flight can be assigned.
        //it should check if we can make a cycle and if we cant dont mark it if we need it use it for deadheading.


        //after loop finishes give an option to run it again with different data.
        std::cout << "if you wish to exit press q else press r: " << std::endl;
        std::cin >> exit;
    }
    std::cout << "Exitted the program.";
    return 0;
}


