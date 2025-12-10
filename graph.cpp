#include "graph.h"

// Constructor - initialize graph
AirspaceGraph::AirspaceGraph() {
    nodeCount = 0;
    for (int i = 0; i < MAX_NODES; i++) {
        adjacencyList[i] = new AdjacencyList();
    }
    clearGrid();
}

// Destructor - clean up adjacency lists
AirspaceGraph::~AirspaceGraph() {
    for (int i = 0; i < MAX_NODES; ++i) {
        delete adjacencyList[i];
    }
}

// Add a node (airport or waypoint) to the graph
void AirspaceGraph::addNode(string name, int x, int y, bool isAirport) {
    if (nodeCount >= MAX_NODES) return;
    nodes[nodeCount].id = nodeCount;
    nodes[nodeCount].name = name;
    nodes[nodeCount].pos.x = x;
    nodes[nodeCount].pos.y = y;
    nodes[nodeCount].isAirport = isAirport;
    nodeCount++;
}

// Add an edge (flight path) between two nodes
void AirspaceGraph::addEdge(int fromId, int toId, int weight) {
    if (fromId < nodeCount && toId < nodeCount) {
        adjacencyList[fromId]->push_back({ toId, weight });
    }
}

// Clear and reset the radar grid
void AirspaceGraph::clearGrid() {
    for (int y = 0; y < GRID_HEIGHT; y++) {
        for (int x = 0; x < GRID_WIDTH; x++) {
            grid[y][x] = '.';
        }
    }
    for (int i = 0; i < nodeCount; i++) {
        if (nodes[i].pos.x >= 0 && nodes[i].pos.x < GRID_WIDTH &&
            nodes[i].pos.y >= 0 && nodes[i].pos.y < GRID_HEIGHT) {
            grid[nodes[i].pos.y][nodes[i].pos.x] = (nodes[i].isAirport ? 'A' : 'W');
        }
    }
}

// Update plane position with collision check - Module E
void AirspaceGraph::updatePlanePosition(Flight* f, int newX, int newY) {
    if (newX < 0 || newX >= GRID_WIDTH || newY < 0 || newY >= GRID_HEIGHT) {
        setColor(BRIGHT_RED);
        cout << "[ERROR] Cannot move " << f->id << ". Coordinate out of bounds.\n";
        resetColor();
        return;
    }

    if (grid[newY][newX] == 'P') {
        setColor(BRIGHT_RED);
        cout << "[COLLISION ALERT] Sector (" << newX << ", " << newY << ") is occupied! Holding " << f->id << endl;
        resetColor();
        return;
    }

    grid[f->position.y][f->position.x] = '.';
    f->position.x = newX;
    f->position.y = newY;
    grid[newY][newX] = 'P';
    setColor(BRIGHT_GREEN);
    cout << "[SUCCESS] Flight " << f->id << " moved to (" << newX << ", " << newY << ").\n";
    resetColor();
}

// Display the radar grid - Module A visualization
void AirspaceGraph::displayRadar() {
    clearScreen();
    setColor(BRIGHT_CYAN);
    animateText("\n===============================================================\n", 2);
    animateText("              SKYNET AIR TRAFFIC CONTROL RADAR                \n", 3);
    cout << "              Grid: " << GRID_WIDTH << "x" << GRID_HEIGHT << " Airspace Monitor                \n";
    animateText("===============================================================\n", 2);
    resetColor();
    
    setColor(BRIGHT_YELLOW);
    cout << "\n   ";
    for (int x = 0; x < GRID_WIDTH; x++) {
        cout << (x % 10) << " ";
    }
    cout << "\n";
    resetColor();

    for (int y = 0; y < GRID_HEIGHT; y++) {
        setColor(BRIGHT_YELLOW);
        cout << setw(2) << y << " ";
        resetColor();
        for (int x = 0; x < GRID_WIDTH; x++) {
            char cell = grid[y][x];
            if (cell == 'A') {
                setColor(BRIGHT_GREEN);
                cout << "A ";
            } else if (cell == 'P') {
                setColor(BRIGHT_RED);
                cout << "P ";
            } else if (cell == 'W') {
                setColor(BRIGHT_CYAN);
                cout << "W ";
            } else {
                setColor(GRAY);
                cout << ". ";
            }
            resetColor();
        }
        for (int i = 0; i < nodeCount; i++) {
            if (nodes[i].pos.y == y) {
                setColor(BRIGHT_YELLOW);
                cout << " <- " << nodes[i].name;
                if (nodes[i].isAirport) {
                    setColor(BRIGHT_GREEN);
                    cout << " (Airport)";
                } else {
                    setColor(BRIGHT_CYAN);
                    cout << " (Waypoint)";
                }
                resetColor();
                break;
            }
        }
        cout << endl;
    }
    setColor(BRIGHT_CYAN);
    cout << "\n===============================================================\n";
    resetColor();
    setColor(BRIGHT_YELLOW);
    cout << "Legend: ";
    setColor(BRIGHT_GREEN);
    cout << "A=Airport  ";
    setColor(BRIGHT_RED);
    cout << "P=Plane  ";
    setColor(BRIGHT_CYAN);
    cout << "W=Waypoint  ";
    setColor(GRAY);
    cout << ".=Empty\n";
    resetColor();
}

// Print path recursively
void AirspaceGraph::printPath(int parent[], int j) {
    if (parent[j] == -1) {
        cout << nodes[j].name;
        return;
    }
    printPath(parent, parent[j]);
    cout << " -> " << nodes[j].name;
}

// Find shortest path using Dijkstra's algorithm - Module A
void AirspaceGraph::findShortestPath(Coordinates startPos) {
    clearScreen();
    setColor(BRIGHT_CYAN);
    cout << "\n===============================================================\n";
    cout << "              CALCULATING SAFE ROUTE...                      \n";
    cout << "===============================================================\n";
    resetColor();
    
    // Animated progress bar
    showLoadingAnimation("Analyzing airspace");
    delay(200);
    showProgressBar(20, "Scanning nodes");
    delay(200);
    showProgressBar(40, "Calculating distances");
    delay(200);
    showProgressBar(60, "Finding shortest path");
    delay(200);
    showProgressBar(80, "Optimizing route");
    delay(200);
    showProgressBar(100, "Route calculation complete");
    cout << endl;
    
    int startNodeIdx = -1;
    double minDistance = 9999.0;

    // Find nearest node to starting position
    for (int i = 0; i < nodeCount; i++) {
        double dx = (double)startPos.x - nodes[i].pos.x;
        double dy = (double)startPos.y - nodes[i].pos.y;
        double distanceSq = power(dx, 2) + power(dy, 2);
        double d = squareRoot(distanceSq);

        if (d < minDistance) {
            minDistance = d;
            startNodeIdx = i;
        }
    }

    if (startNodeIdx == -1) {
        setColor(BRIGHT_RED);
        cout << "[ERROR] Airspace has no defined Waypoints or Airports.\n";
        resetColor();
        return;
    }
    
    setColor(BRIGHT_YELLOW);
    cout << "Starting from nearest point: " << nodes[startNodeIdx].name << endl;
    resetColor();

    // Dijkstra's algorithm
    int dist[MAX_NODES];
    int parent[MAX_NODES];
    bool visited[MAX_NODES];

    for (int i = 0; i < nodeCount; i++) {
        dist[i] = INF;
        visited[i] = false;
        parent[i] = -1;
    }

    dist[startNodeIdx] = 0;

    for (int i = 0; i < nodeCount - 1; i++) {
        int u = -1;
        int minVal = INF;

        for (int v = 0; v < nodeCount; v++) {
            if (!visited[v] && dist[v] < minVal) {
                minVal = dist[v];
                u = v;
            }
        }

        if (u == -1) break;
        visited[u] = true;

        EdgeListNode* curr = adjacencyList[u]->head;
        while (curr != nullptr) {
            int v = curr->data.toNodeId;
            int weight = curr->data.weight;

            if (!visited[v] && dist[u] != INF && dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                parent[v] = u;
            }
            curr = curr->next;
        }
    }

    // Find nearest airport
    int targetAirport = -1;
    int bestDist = INF;

    for (int i = 0; i < nodeCount; i++) {
        if (nodes[i].isAirport && dist[i] < bestDist) {
            bestDist = dist[i];
            targetAirport = i;
        }
    }

    if (targetAirport != -1 && bestDist != INF) {
        setColor(BRIGHT_GREEN);
        cout << "\n===============================================================\n";
        cout << "              ROUTE FOUND SUCCESSFULLY                      \n";
        cout << "===============================================================\n";
        resetColor();
        setColor(BRIGHT_YELLOW);
        cout << "Destination: " << nodes[targetAirport].name << endl;
        cout << "Total Distance: " << bestDist << " km" << endl;
        cout << "Path: ";
        resetColor();
        setColor(BRIGHT_CYAN);
        printPath(parent, targetAirport);
        cout << endl;
        resetColor();
    } else {
        setColor(BRIGHT_RED);
        cout << "[ERROR] No safe route found to any airport.\n";
        resetColor();
    }
}

