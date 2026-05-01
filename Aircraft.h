#ifndef AIRCRAFT_H
#define AIRCRAFT_H

#include <string>
using namespace std;


struct Aircraft {
    string flightID;      
    string model;         
    int fuelLevel;        
    string origin;        
    string destination;   
    int priority;         
    string status;        
    int gridX, gridY;     
    long long timestamp;  

    
    Aircraft();
    Aircraft(string id, string mdl, int fuel, string orig, string dest, int pri);
};

#endif