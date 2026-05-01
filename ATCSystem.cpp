
#include "ATCSystem.h"
#include <iostream>
#include <fstream>
#include <ctime>
using namespace std;


ATCSystem::ATCSystem() {
    airspace = new Graph(50);
    landingQueue = new MinHeap(100);
    registry = new HashTable(50);
    flightLog = new AVLTree();
    radar = new Radar();

    
    initializeAirspace();
}


void ATCSystem::initializeAirspace() {
    
    airspace->addNode("JFK", 2, 2, true);
    airspace->addNode("LHR", 17, 2, true);
    airspace->addNode("DXB", 17, 17, true);
    airspace->addNode("HND", 2, 17, true);

    
    airspace->addNode("WP1", 10, 5, false);
    airspace->addNode("WP2", 5, 10, false);
    airspace->addNode("WP3", 15, 10, false);
    airspace->addNode("WP4", 10, 15, false);

    
    airspace->addEdge("JFK", "WP1", 150);
    airspace->addEdge("JFK", "WP2", 120);
    airspace->addEdge("LHR", "WP1", 150);
    airspace->addEdge("LHR", "WP3", 120);
    airspace->addEdge("DXB", "WP3", 150);
    airspace->addEdge("DXB", "WP4", 120);
    airspace->addEdge("HND", "WP2", 150);
    airspace->addEdge("HND", "WP4", 120);

    
    airspace->addEdge("WP1", "WP3", 100);
    airspace->addEdge("WP3", "WP1", 100);
    airspace->addEdge("WP2", "WP4", 100);
    airspace->addEdge("WP4", "WP2", 100);

    
    airspace->addEdge("WP1", "JFK", 150);
    airspace->addEdge("WP1", "LHR", 150);
    airspace->addEdge("WP2", "JFK", 120);
    airspace->addEdge("WP2", "HND", 150);
    airspace->addEdge("WP3", "LHR", 120);
    airspace->addEdge("WP3", "DXB", 150);
    airspace->addEdge("WP4", "HND", 120);
    airspace->addEdge("WP4", "DXB", 120);
}


ATCSystem::~ATCSystem() {
    delete airspace;
    delete landingQueue;
    delete registry;
    delete flightLog;
    delete radar;
}


long long ATCSystem::getCurrentTime() {
    return (long long)time(nullptr);
}


void ATCSystem::addAirport(string name, int x, int y) {
    airspace->addNode(name, x, y, true);
    cout << "\n[SUCCESS] Airport '" << name << "' added at position ("
        << x << "," << y << ")\n";
}


void ATCSystem::addWaypoint(string name, int x, int y) {
    airspace->addNode(name, x, y, false);
    cout << "\n[SUCCESS] Waypoint '" << name << "' added at position ("
        << x << "," << y << ")\n";
}


void ATCSystem::addFlightCorridor(string from, string to, int distance) {
    airspace->addEdge(from, to, distance);
    cout << "\n[SUCCESS] Flight corridor added: " << from << " -> "
        << to << " (" << distance << " km)\n";
}


void ATCSystem::removeNode(string name) {
    
    cout << "\n[INFO] Remove node feature requires Graph::removeNode() implementation\n";
    cout << "Node '" << name << "' marked for removal.\n";
}


void ATCSystem::addFlight(string flightID, string model, int fuel, string origin,
    string dest, int priority, int startX, int startY) {
    Aircraft newAircraft(flightID, model, fuel, origin, dest, priority);
    newAircraft.gridX = startX;
    newAircraft.gridY = startY;
    newAircraft.status = "Flying";

    
    registry->insert(newAircraft);

    
    landingQueue->insert(newAircraft);

    cout << "\n[SUCCESS] Flight " << flightID << " added successfully!\n";
    cout << "  Position: (" << startX << "," << startY << ")\n";
    cout << "  Priority: " << priority << " | Fuel: " << fuel << "%\n";
}


void ATCSystem::declareEmergency(string flightID) {
    Aircraft* aircraft = registry->search(flightID);
    if (aircraft == nullptr) {
        cout << "\n[ERROR] Flight " << flightID << " not found!\n";
        return;
    }

    aircraft->priority = 1; 
    aircraft->status = "Emergency";
    landingQueue->decreaseKey(flightID, 1);

    cout << "\n[WARNING] EMERGENCY DECLARED for " << flightID << "!\n";
    cout << "  Priority elevated to CRITICAL (1)\n";
}


void ATCSystem::processLanding() {
    if (landingQueue->isEmpty()) {
        cout << "\n[ERROR] No aircraft in landing queue!\n";
        return;
    }

    
    cout << "\n============================================\n";
    cout << "           LANDING QUEUE STATUS             \n";
    cout << "============================================\n";
    landingQueue->displayQueue();

    Aircraft landingAircraft = landingQueue->extractMin();
    landingAircraft.status = "Landed";
    landingAircraft.timestamp = getCurrentTime();

    
    registry->remove(landingAircraft.flightID);

    
    flightLog->insert(landingAircraft);

    cout << "\n============================================\n";
    cout << "           PROCESSING LANDING               \n";
    cout << "============================================\n";
    cout << "\n[SUCCESS] Flight " << landingAircraft.flightID << " has LANDED!\n";
    cout << "  Origin: " << landingAircraft.origin << "\n";
    cout << "  Destination: " << landingAircraft.destination << "\n";
    cout << "  Fuel Remaining: " << landingAircraft.fuelLevel << "%\n";

    
    if (!landingQueue->isEmpty()) {
        cout << "\n--- REMAINING QUEUE ---\n";
        landingQueue->displayQueue();
    }
    else {
        cout << "\n[INFO] Landing queue is now empty.\n";
    }
}


void ATCSystem::searchFlight(string flightID) {
    Aircraft* aircraft = registry->search(flightID);
    if (aircraft == nullptr) {
        cout << "\n[ERROR] Flight " << flightID << " not found in active registry!\n";
        return;
    }

    cout << "\n============================================\n";
    cout << "         FLIGHT INFORMATION               \n";
    cout << "============================================\n";
    cout << "  Flight ID: " << aircraft->flightID << "\n";
    cout << "  Model: " << aircraft->model << "\n";
    cout << "  Status: " << aircraft->status << "\n";
    cout << "  Origin: " << aircraft->origin << "\n";
    cout << "  Destination: " << aircraft->destination << "\n";
    cout << "  Fuel Level: " << aircraft->fuelLevel << "%\n";
    cout << "  Priority: " << aircraft->priority;
    if (aircraft->priority == 1) cout << " (CRITICAL)";
    else if (aircraft->priority == 2) cout << " (HIGH)";
    else if (aircraft->priority == 3) cout << " (MEDIUM)";
    else cout << " (LOW)";
    cout << "\n  Position: (" << aircraft->gridX << "," << aircraft->gridY << ")\n";
    cout << "============================================\n";
}


void ATCSystem::findSafeRouteForFlight(string flightID) {
    Aircraft* aircraft = registry->search(flightID);
    if (aircraft == nullptr) {
        cout << "\n[ERROR] Flight " << flightID << " not found!\n";
        return;
    }

    
    int currentX = aircraft->gridX;
    int currentY = aircraft->gridY;

    
    string currentLocation = airspace->getNodeAtPosition(currentX, currentY);

    if (currentLocation.empty()) {
        cout << "\n[WARNING] Aircraft not at a known node position.\n";
        cout << "Finding nearest waypoint from (" << currentX << "," << currentY << ")...\n";
        
        cout << "[ERROR] Aircraft must be at a waypoint or airport to calculate route.\n";
        return;
    }

    cout << "\n============================================\n";
    cout << "    EMERGENCY ROUTE CALCULATION          \n";
    cout << "============================================\n";
    cout << "  Flight: " << flightID << "\n";
    cout << "  Current Location: " << currentLocation << "\n";
    cout << "  Fuel Level: " << aircraft->fuelLevel << "%\n";
    cout << "============================================\n\n";

    
    GraphNode* nodes = airspace->getNodes();
    int nodeCount = airspace->getNodeCount();

    string bestAirport = "";
    int minDistance = 999999;
    string bestPath[50];
    int bestPathLength = 0;

    cout << "DISTANCES TO ALL AIRPORTS:\n";
    cout << "--------------------------------------------\n";

    for (int i = 0; i < nodeCount; i++) {
        if (nodes[i].isAirport && nodes[i].name != currentLocation) {
            string path[50];
            int pathLength = 0;
            int totalDistance = 0;

            airspace->dijkstraToTarget(currentLocation, nodes[i].name,
                path, pathLength, totalDistance);

            if (pathLength > 0) {
                cout << "  -> " << nodes[i].name << ": " << totalDistance << " km\n";
                cout << "     Route: ";
                for (int j = 0; j < pathLength; j++) {
                    cout << path[j];
                    if (j < pathLength - 1) cout << " -> ";
                }
                cout << "\n\n";

                
                if (totalDistance < minDistance) {
                    minDistance = totalDistance;
                    bestAirport = nodes[i].name;
                    bestPathLength = pathLength;
                    for (int j = 0; j < pathLength; j++) {
                        bestPath[j] = path[j];
                    }
                }
            }
        }
    }

    if (bestAirport.empty()) {
        cout << "[ERROR] No reachable airports found!\n";
        return;
    }

    cout << "============================================\n";
    cout << "  RECOMMENDED ROUTE (SHORTEST PATH)      \n";
    cout << "============================================\n";
    cout << "  Nearest Airport: " << bestAirport << "\n";
    cout << "  Total Distance: " << minDistance << " km\n";
    cout << "  Route: ";
    for (int i = 0; i < bestPathLength; i++) {
        cout << bestPath[i];
        if (i < bestPathLength - 1) cout << " -> ";
    }
    cout << "\n============================================\n";

    
    if (aircraft->fuelLevel < 20) {
        cout << "\n[CRITICAL WARNING] Low fuel! Immediate landing required!\n";
    }
}


void ATCSystem::displayRadar() {
    radar->clear();
    radar->markNodes(airspace);

    
    Aircraft allAircraft[100];
    int count = 0;
    registry->getAllAircraft(allAircraft, count);

    radar->markAircraft(allAircraft, count);
    radar->display();

    
    radar->displayLocations(airspace, allAircraft, count);

    
    if (!landingQueue->isEmpty()) {
        Aircraft next = landingQueue->peek();
        cout << "  >> Next to Land: " << next.flightID
            << " (Priority: " << next.priority << ")\n";
    }
    else {
        cout << "  >> Landing Queue: Empty\n";
    }

    cout << "  >> Active Flights: " << count << "\n";
    cout << "  >> Logged Flights: " << flightLog->getCount() << "\n\n";
}


void ATCSystem::printFlightLog() {
    flightLog->printInOrder();
}


void ATCSystem::saveState(string filename) {
    ofstream file(filename.c_str());
    if (!file.is_open()) {
        cout << "\n[ERROR] Could not save to file!\n";
        return;
    }

    
    Aircraft allAircraft[100];
    int count = 0;
    registry->getAllAircraft(allAircraft, count);

    file << "REGISTRY " << count << "\n";
    for (int i = 0; i < count; i++) {
        file << allAircraft[i].flightID << " "
            << allAircraft[i].model << " "
            << allAircraft[i].fuelLevel << " "
            << allAircraft[i].origin << " "
            << allAircraft[i].destination << " "
            << allAircraft[i].priority << " "
            << allAircraft[i].gridX << " "
            << allAircraft[i].gridY << "\n";
    }

    
    Aircraft logs[100];
    int logCount = 0;
    flightLog->getAllLogs(logs, logCount);

    file << "LOGS " << logCount << "\n";
    for (int i = 0; i < logCount; i++) {
        file << logs[i].flightID << " "
            << logs[i].status << " "
            << logs[i].timestamp << " "
            << logs[i].origin << " "
            << logs[i].destination << "\n";
    }

    file.close();
    cout << "\n[SUCCESS] System state saved successfully to " << filename << "!\n";
}


void ATCSystem::loadState(string filename) {
    ifstream file(filename.c_str());
    if (!file.is_open()) {
        cout << "\n[ERROR] Could not load file!\n";
        return;
    }

    string section;
    int count;

    file >> section >> count;
    if (section == "REGISTRY") {
        for (int i = 0; i < count; i++) {
            Aircraft aircraft;
            file >> aircraft.flightID >> aircraft.model >> aircraft.fuelLevel
                >> aircraft.origin >> aircraft.destination >> aircraft.priority
                >> aircraft.gridX >> aircraft.gridY;
            aircraft.status = "Flying";
            registry->insert(aircraft);
            landingQueue->insert(aircraft);
        }
    }

    file >> section >> count;
    if (section == "LOGS") {
        for (int i = 0; i < count; i++) {
            Aircraft aircraft;
            file >> aircraft.flightID >> aircraft.status >> aircraft.timestamp
                >> aircraft.origin >> aircraft.destination;
            flightLog->insert(aircraft);
        }
    }

    file.close();
    cout << "\n[SUCCESS] System state loaded successfully from " << filename << "!\n";
}


void ATCSystem::displayAirspace() {
    airspace->displayNodes();
}