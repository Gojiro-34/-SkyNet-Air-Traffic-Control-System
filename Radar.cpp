#include "Radar.h"
#include <iostream>
using namespace std;


Radar::Radar() {
    clear();
}


void Radar::clear() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = '.';
        }
    }
}


void Radar::displayLocations(Graph* graph, Aircraft* aircraft, int count) {
    cout << "\n=== LOCATION DETAILS ===\n\n";

    
    cout << "AIRPORTS:\n";
    GraphNode* nodes = graph->getNodes();
    int nodeCount = graph->getNodeCount();

    for (int i = 0; i < nodeCount; i++) {
        if (nodes[i].isAirport) {
            cout << "  " << nodes[i].name << " at ("
                << nodes[i].gridX << "," << nodes[i].gridY << ")\n";
        }
    }

    
    cout << "\nWAYPOINTS:\n";
    for (int i = 0; i < nodeCount; i++) {
        if (!nodes[i].isAirport) {
            cout << "  " << nodes[i].name << " at ("
                << nodes[i].gridX << "," << nodes[i].gridY << ")\n";
        }
    }

    
    cout << "\nAIRCRAFT:\n";
    if (count == 0) {
        cout << "  No active aircraft\n";
    }
    else {
        for (int i = 0; i < count; i++) {
            cout << "  " << aircraft[i].flightID << " ("
                << aircraft[i].model << ") at ("
                << aircraft[i].gridX << "," << aircraft[i].gridY
                << ") - Status: " << aircraft[i].status << "\n";
        }
    }
    cout << "\n========================\n";
}


void Radar::markNodes(Graph* graph) {
    GraphNode* nodes = graph->getNodes();
    int count = graph->getNodeCount();

    for (int i = 0; i < count; i++) {
        int x = nodes[i].gridX;
        int y = nodes[i].gridY;
        if (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE) {
            if (nodes[i].isAirport) {
                grid[y][x] = 'A'; 
            }
            else {
                grid[y][x] = 'W'; 
            }
        }
    }
}


void Radar::markAircraft(Aircraft* aircraft, int count) {
    for (int i = 0; i < count; i++) {
        int x = aircraft[i].gridX;
        int y = aircraft[i].gridY;
        if (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE) {
            grid[y][x] = 'P'; 
        }
    }
}


bool Radar::isOccupied(int x, int y, Aircraft* aircraft, int count, string excludeFlightID) {
    for (int i = 0; i < count; i++) {
        if (aircraft[i].gridX == x && aircraft[i].gridY == y) {
            if (excludeFlightID == "" || aircraft[i].flightID != excludeFlightID) {
                return true;
            }
        }
    }
    return false;
}


void Radar::display() {
    cout << "\n";
    cout << "   ============================================\n";
    cout << "           SKYNET RADAR DISPLAY              \n";
    cout << "   ============================================\n";
    cout << "     ";
    for (int i = 0; i < GRID_SIZE; i++) {
        cout << i % 10 << " ";
    }
    cout << "\n   +";
    for (int i = 0; i < GRID_SIZE * 2; i++) cout << "-";
    cout << "+\n";

    for (int i = 0; i < GRID_SIZE; i++) {
        cout << (i < 10 ? " " : "") << i << " |";
        for (int j = 0; j < GRID_SIZE; j++) {
            cout << grid[i][j] << " ";
        }
        cout << "|\n";
    }

    cout << "   +";
    for (int i = 0; i < GRID_SIZE * 2; i++) cout << "-";
    cout << "+\n";

    cout << "\n   Legend: A=Airport  W=Waypoint  P=Plane  .=Empty\n\n";
}


int Radar::getGridSize() {
    return GRID_SIZE;
}