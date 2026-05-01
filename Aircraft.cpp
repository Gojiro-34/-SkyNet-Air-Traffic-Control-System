#include "Aircraft.h"


Aircraft::Aircraft() {
    flightID = "";
    model = "";
    fuelLevel = 100;
    origin = "";
    destination = "";
    priority = 3;
    status = "Flying";
    gridX = 0;
    gridY = 0;
    timestamp = 0;
}


Aircraft::Aircraft(string id, string mdl, int fuel, string orig, string dest, int pri) {
    flightID = id;
    model = mdl;
    fuelLevel = fuel;
    origin = orig;
    destination = dest;
    priority = pri;
    status = "Flying";
    gridX = 0;
    gridY = 0;
    timestamp = 0;
}