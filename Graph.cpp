#include "Graph.h"
#include <iostream>
using namespace std;


Edge::Edge(int dest, int w) {
    destination = dest;
    weight = w;
    next = nullptr;
}


GraphNode::GraphNode() {
    name = "";
    gridX = 0;
    gridY = 0;
    edges = nullptr;
    isAirport = false;
}


Graph::Graph(int cap) {
    capacity = cap;
    nodeCount = 0;
    nodes = new GraphNode[capacity];
}


Graph::~Graph() {
    
    for (int i = 0; i < nodeCount; i++) {
        Edge* current = nodes[i].edges;
        while (current != nullptr) {
            Edge* temp = current;
            current = current->next;
            delete temp;
        }
    }
    delete[] nodes;
}


int Graph::findNode(string name) {
    for (int i = 0; i < nodeCount; i++) {
        if (nodes[i].name == name) {
            return i;
        }
    }
    return -1;
}


void Graph::addNode(string name, int x, int y, bool airport) {
    if (nodeCount >= capacity) return;

    nodes[nodeCount].name = name;
    nodes[nodeCount].gridX = x;
    nodes[nodeCount].gridY = y;
    nodes[nodeCount].isAirport = airport;
    nodes[nodeCount].edges = nullptr;
    nodeCount++;
}


void Graph::addEdge(string from, string to, int weight) {
    int fromIndex = findNode(from);
    int toIndex = findNode(to);

    if (fromIndex == -1 || toIndex == -1) return;

    
    Edge* newEdge = new Edge(toIndex, weight);
    newEdge->next = nodes[fromIndex].edges;
    nodes[fromIndex].edges = newEdge;
}


void Graph::dijkstra(string startNode, string* path, int& pathLength, int& totalDistance) {
    int start = findNode(startNode);
    if (start == -1) {
        pathLength = 0;
        return;
    }

    
    int* dist = new int[nodeCount];
    bool* visited = new bool[nodeCount];
    int* parent = new int[nodeCount];

    
    for (int i = 0; i < nodeCount; i++) {
        dist[i] = 999999; 
        visited[i] = false;
        parent[i] = -1;
    }
    dist[start] = 0;

    
    for (int count = 0; count < nodeCount - 1; count++) {
        
        int minDist = 999999;
        int minIndex = -1;
        for (int i = 0; i < nodeCount; i++) {
            if (!visited[i] && dist[i] < minDist) {
                minDist = dist[i];
                minIndex = i;
            }
        }

        if (minIndex == -1) break;
        visited[minIndex] = true;

        
        Edge* edge = nodes[minIndex].edges;
        while (edge != nullptr) {
            int v = edge->destination;
            if (!visited[v] && dist[minIndex] + edge->weight < dist[v]) {
                dist[v] = dist[minIndex] + edge->weight;
                parent[v] = minIndex;
            }
            edge = edge->next;
        }
    }

    
    int nearestAirport = -1;
    int minAirportDist = 999999;
    for (int i = 0; i < nodeCount; i++) {
        if (nodes[i].isAirport && i != start && dist[i] < minAirportDist) {
            minAirportDist = dist[i];
            nearestAirport = i;
        }
    }

    
    if (nearestAirport != -1) {
        int tempPath[50];
        int tempLength = 0;
        int current = nearestAirport;

        while (current != -1) {
            tempPath[tempLength++] = current;
            current = parent[current];
        }

        
        pathLength = tempLength;
        for (int i = 0; i < tempLength; i++) {
            path[i] = nodes[tempPath[tempLength - 1 - i]].name;
        }
        totalDistance = dist[nearestAirport];
    }
    else {
        pathLength = 0;
        totalDistance = 0;
    }

    delete[] dist;
    delete[] visited;
    delete[] parent;
}


bool Graph::getNodePosition(string name, int& x, int& y) {
    int index = findNode(name);
    if (index != -1) {
        x = nodes[index].gridX;
        y = nodes[index].gridY;
        return true;
    }
    return false;
}


string Graph::getNodeAtPosition(int x, int y) {
    for (int i = 0; i < nodeCount; i++) {
        if (nodes[i].gridX == x && nodes[i].gridY == y) {
            return nodes[i].name;
        }
    }
    return "";
}


void Graph::displayNodes() {
    cout << "\n===== Airspace Nodes =====\n";
    for (int i = 0; i < nodeCount; i++) {
        cout << nodes[i].name << " (" << nodes[i].gridX << "," << nodes[i].gridY << ")";
        if (nodes[i].isAirport) cout << " [AIRPORT]";
        cout << " -> ";

        Edge* edge = nodes[i].edges;
        while (edge != nullptr) {
            cout << nodes[edge->destination].name << "(" << edge->weight << "km) ";
            edge = edge->next;
        }
        cout << endl;
    }
    cout << "==========================\n";
}


int Graph::getNodeCount() {
    return nodeCount;
}


GraphNode* Graph::getNodes() {
    return nodes;
}




void Graph::dijkstraToTarget(string startNode, string targetNode,
    string* path, int& pathLength, int& totalDistance) {
    int start = findNode(startNode);
    int target = findNode(targetNode);

    if (start == -1 || target == -1) {
        pathLength = 0;
        totalDistance = 0;
        return;
    }

    
    int* dist = new int[nodeCount];
    bool* visited = new bool[nodeCount];
    int* parent = new int[nodeCount];

    
    for (int i = 0; i < nodeCount; i++) {
        dist[i] = 999999; 
        visited[i] = false;
        parent[i] = -1;
    }
    dist[start] = 0;

    
    for (int count = 0; count < nodeCount - 1; count++) {
        
        int minDist = 999999;
        int minIndex = -1;
        for (int i = 0; i < nodeCount; i++) {
            if (!visited[i] && dist[i] < minDist) {
                minDist = dist[i];
                minIndex = i;
            }
        }

        if (minIndex == -1) break;
        visited[minIndex] = true;

        
        if (minIndex == target) break;

        
        Edge* edge = nodes[minIndex].edges;
        while (edge != nullptr) {
            int v = edge->destination;
            if (!visited[v] && dist[minIndex] + edge->weight < dist[v]) {
                dist[v] = dist[minIndex] + edge->weight;
                parent[v] = minIndex;
            }
            edge = edge->next;
        }
    }

    
    if (dist[target] != 999999) {
        int tempPath[50];
        int tempLength = 0;
        int current = target;

        while (current != -1) {
            tempPath[tempLength++] = current;
            current = parent[current];
        }

        
        pathLength = tempLength;
        for (int i = 0; i < tempLength; i++) {
            path[i] = nodes[tempPath[tempLength - 1 - i]].name;
        }
        totalDistance = dist[target];
    }
    else {
        pathLength = 0;
        totalDistance = 0;
    }

    delete[] dist;
    delete[] visited;
    delete[] parent;
}