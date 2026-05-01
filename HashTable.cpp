#include "HashTable.h"


HashNode::HashNode(Aircraft aircraft) {
    data = aircraft;
    next = nullptr;
}


HashTable::HashTable(int size) {
    tableSize = size;
    table = new HashNode * [tableSize];
    for (int i = 0; i < tableSize; i++) {
        table[i] = nullptr;
    }
}


HashTable::~HashTable() {
    for (int i = 0; i < tableSize; i++) {
        HashNode* current = table[i];
        while (current != nullptr) {
            HashNode* temp = current;
            current = current->next;
            delete temp;
        }
    }
    delete[] table;
}


int HashTable::hashFunction(string key) {
    int sum = 0;
    for (int i = 0; i < key.length(); i++) {
        sum += (int)key[i];
    }
    return sum % tableSize;
}


void HashTable::insert(Aircraft aircraft) {
    int index = hashFunction(aircraft.flightID);

    
    HashNode* current = table[index];
    while (current != nullptr) {
        if (current->data.flightID == aircraft.flightID) {
            current->data = aircraft;
            return;
        }
        current = current->next;
    }

    
    HashNode* newNode = new HashNode(aircraft);
    newNode->next = table[index];
    table[index] = newNode;
}


Aircraft* HashTable::search(string flightID) {
    int index = hashFunction(flightID);
    HashNode* current = table[index];

    while (current != nullptr) {
        if (current->data.flightID == flightID) {
            return &(current->data);
        }
        current = current->next;
    }

    return nullptr; 
}


bool HashTable::update(string flightID, Aircraft updatedAircraft) {
    Aircraft* aircraft = search(flightID);
    if (aircraft != nullptr) {
        *aircraft = updatedAircraft;
        return true;
    }
    return false;
}


bool HashTable::remove(string flightID) {
    int index = hashFunction(flightID);
    HashNode* current = table[index];
    HashNode* prev = nullptr;

    while (current != nullptr) {
        if (current->data.flightID == flightID) {
            if (prev == nullptr) {
                table[index] = current->next;
            }
            else {
                prev->next = current->next;
            }
            delete current;
            return true;
        }
        prev = current;
        current = current->next;
    }

    return false;
}


void HashTable::getAllAircraft(Aircraft* arr, int& count) {
    count = 0;
    for (int i = 0; i < tableSize; i++) {
        HashNode* current = table[i];
        while (current != nullptr) {
            arr[count++] = current->data;
            current = current->next;
        }
    }
}