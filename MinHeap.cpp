#include "MinHeap.h"
#include <iostream>

MinHeap::MinHeap(int cap) {
    capacity = cap;
    size = 0;
    heap = new Aircraft[capacity];
}


MinHeap::~MinHeap() {
    delete[] heap;
}


int MinHeap::parent(int i) {
    return (i - 1) / 2;
}


int MinHeap::leftChild(int i) {
    return 2 * i + 1;
}


int MinHeap::rightChild(int i) {
    return 2 * i + 2;
}


void MinHeap::swap(Aircraft& a, Aircraft& b) {
    Aircraft temp = a;
    a = b;
    b = temp;
}


void MinHeap::heapifyUp(int index) {
    while (index > 0 && heap[parent(index)].priority > heap[index].priority) {
        swap(heap[parent(index)], heap[index]);
        index = parent(index);
    }
}


void MinHeap::heapifyDown(int index) {
    int minIndex = index;
    int left = leftChild(index);
    int right = rightChild(index);

    if (left < size && heap[left].priority < heap[minIndex].priority)
        minIndex = left;

    if (right < size && heap[right].priority < heap[minIndex].priority)
        minIndex = right;

    if (minIndex != index) {
        swap(heap[index], heap[minIndex]);
        heapifyDown(minIndex);
    }
}


void MinHeap::insert(Aircraft aircraft) {
    if (size == capacity) {
        
        capacity *= 2;
        Aircraft* newHeap = new Aircraft[capacity];
        for (int i = 0; i < size; i++) {
            newHeap[i] = heap[i];
        }
        delete[] heap;
        heap = newHeap;
    }

    heap[size] = aircraft;
    heapifyUp(size);
    size++;
}


Aircraft MinHeap::extractMin() {
    if (size == 0) {
        return Aircraft(); 
    }

    Aircraft minAircraft = heap[0];
    heap[0] = heap[size - 1];
    size--;
    heapifyDown(0);

    return minAircraft;
}


Aircraft MinHeap::peek() {
    if (size == 0)
        return Aircraft();
    return heap[0];
}


void MinHeap::decreaseKey(string flightID, int newPriority) {
    int index = -1;

    
    for (int i = 0; i < size; i++) {
        if (heap[i].flightID == flightID) {
            index = i;
            break;
        }
    }

    if (index == -1) return; 

    if (newPriority < heap[index].priority) {
        heap[index].priority = newPriority;
        heapifyUp(index);
    }
}


bool MinHeap::isEmpty() {
    return size == 0;
}


int MinHeap::getSize() {
    return size;
}


void MinHeap::displayAll(Aircraft* arr, int& count) {
    count = size;
    for (int i = 0; i < size; i++) {
        arr[i] = heap[i];
    }
}


void MinHeap::displayQueue() {
    if (size == 0) {
        cout << "  Queue is empty\n";
        return;
    }

    cout << "\n=== LANDING QUEUE (Priority Order) ===\n";
    cout << "Position | Flight ID | Priority | Fuel | Status\n";
    cout << "---------|-----------|----------|------|----------\n";

    for (int i = 0; i < size; i++) {
        cout << "   " << (i + 1) << "     | "
            << heap[i].flightID << "   | "
            << heap[i].priority << "        | "
            << heap[i].fuelLevel << "%  | "
            << heap[i].status << "\n";
    }
    cout << "======================================\n";
}