#ifndef GRAPH_H
#define GRAPH_H

#include <string>
using namespace std;


struct Edge {
    int destination;
    int weight;
    Edge* next;

    Edge(int dest, int w);
};


struct GraphNode {
    string name; 
    int gridX, gridY; 
    Edge* edges; 
    bool isAirport; 

    GraphNode();
};


class Graph {
private:
    GraphNode* nodes;
    int nodeCount;
    int capacity;

    
    int findNode(string name);

public:
    Graph(int cap = 50);
    ~Graph();

    
    void addNode(string name, int x, int y, bool airport);
    void addEdge(string from, string to, int weight);
    void dijkstra(string startNode, string* path, int& pathLength, int& totalDistance);
    void dijkstraToTarget(string startNode, string targetNode,
        string* path, int& pathLength, int& totalDistance);
    bool getNodePosition(string name, int& x, int& y);
    string getNodeAtPosition(int x, int y);
    void displayNodes();

    
    int getNodeCount();
    GraphNode* getNodes();
};

#endif