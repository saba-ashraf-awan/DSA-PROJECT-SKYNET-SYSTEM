#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include "headers.h"

// Forward declaration
struct Flight;

// Edge structure for graph connections
struct Edge {
    int toNodeId;
    int weight;
};

// Node for adjacency list (graph edges)
struct EdgeListNode {
    Edge data;
    EdgeListNode* next;
    EdgeListNode(Edge val) : data(val), next(nullptr) {}
};

// Node for flight list
struct FlightListNode {
    Flight* data;
    FlightListNode* next;
    FlightListNode(Flight* val);
};

// Linked list for graph adjacency
class AdjacencyList {
public:
    EdgeListNode* head;
    AdjacencyList() : head(nullptr) {}
    ~AdjacencyList();
    void push_back(Edge val);
};

// Linked list for all flights
class FlightList {
public:
    FlightListNode* head;
    FlightList() : head(nullptr) {}
    ~FlightList();
    void push_back(Flight* val);
};

#endif

