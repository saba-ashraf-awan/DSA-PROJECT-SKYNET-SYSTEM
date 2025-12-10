#ifndef GRAPH_H
#define GRAPH_H

#include "headers.h"
#include "linkedlist.h"
#include "utils.h"

// Forward declaration
class Flight;

// Graph node structure
struct GraphNode {
    int id;
    string name;
    Coordinates pos;
    bool isAirport;
};

// Airspace Graph class - Module A
class AirspaceGraph {
public:
    GraphNode nodes[MAX_NODES];
    AdjacencyList* adjacencyList[MAX_NODES];
    int nodeCount;
    char grid[GRID_HEIGHT][GRID_WIDTH];

    AirspaceGraph();
    ~AirspaceGraph();
    
    void addNode(string name, int x, int y, bool isAirport);
    void addEdge(int fromId, int toId, int weight);
    void clearGrid();
    void updatePlanePosition(Flight* f, int newX, int newY);
    void displayRadar();
    void findShortestPath(Coordinates startPos);
    
private:
    void printPath(int parent[], int j);
};

#endif

