#ifndef RADAR_H
#define RADAR_H

#include "Graph.h"
#include "Aircraft.h"


class Radar {
private:
    static const int GRID_SIZE = 20;
    char grid[20][20];

public:
    Radar();

    
    void clear();
    void displayLocations(Graph* graph, Aircraft* aircraft, int count);
    void markNodes(Graph* graph);
    void markAircraft(Aircraft* aircraft, int count);
    bool isOccupied(int x, int y, Aircraft* aircraft, int count, string excludeFlightID = "");
    void display();
    int getGridSize();
};

#endif