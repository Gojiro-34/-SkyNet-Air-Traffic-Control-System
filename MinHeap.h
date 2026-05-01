#ifndef MINHEAP_H
#define MINHEAP_H

#include "Aircraft.h"


class MinHeap {
private:
    Aircraft* heap;     
    int capacity;       
    int size;           

    
    int parent(int i);
    int leftChild(int i);
    int rightChild(int i);
    void swap(Aircraft& a, Aircraft& b);
    void heapifyUp(int index);
    void heapifyDown(int index);

public:
    MinHeap(int cap = 100);
    ~MinHeap();

    
    void insert(Aircraft aircraft);
    Aircraft extractMin();
    Aircraft peek();
    void decreaseKey(string flightID, int newPriority);
    bool isEmpty();
    int getSize();
    void displayQueue();
    void displayAll(Aircraft* arr, int& count);
};

#endif