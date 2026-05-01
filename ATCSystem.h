#ifndef ATCSYSTEM_H
#define ATCSYSTEM_H

#include "Graph.h"
#include "MinHeap.h"
#include "HashTable.h"
#include "AVLTree.h"
#include "Radar.h"
#include <string>
using namespace std;


class ATCSystem {
private:
    Graph* airspace;
    MinHeap* landingQueue;
    HashTable* registry;
    AVLTree* flightLog;
    Radar* radar;

    
    long long getCurrentTime();
    void initializeAirspace();

public:
    ATCSystem();
    ~ATCSystem();

    
    void addAirport(string name, int x, int y);
    void addWaypoint(string name, int x, int y);
    void addFlightCorridor(string from, string to, int distance);
    void removeNode(string name);
    void displayAirspace();

    
    void addFlight(string flightID, string model, int fuel, string origin,
        string dest, int priority, int startX, int startY);
    void declareEmergency(string flightID);
    void processLanding();
    void searchFlight(string flightID);

    
    void findSafeRouteForFlight(string flightID);
    void displayRadar();
    void printFlightLog();

    
    void saveState(string filename);
    void loadState(string filename);
};

#endif