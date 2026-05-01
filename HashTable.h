#ifndef HASHTABLE_H
#define HASHTABLE_H

#include "Aircraft.h"


struct HashNode {
    Aircraft data;
    HashNode* next;

    HashNode(Aircraft aircraft);
};


class HashTable {
private:
    HashNode** table;   
    int tableSize;

    
    int hashFunction(string key);

public:
    HashTable(int size = 50);
    ~HashTable();
    
    void insert(Aircraft aircraft);
    Aircraft* search(string flightID);
    bool update(string flightID, Aircraft updatedAircraft);
    bool remove(string flightID);
    void getAllAircraft(Aircraft* arr, int& count);
};

#endif