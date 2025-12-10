#include "headers.h"
#include "utils.h"
#include "linkedlist.h"
#include "graph.h"
#include "heap.h"
#include "hashtable.h"
#include "avltree.h"
#include "globals.h"

// Function prototypes
void addNewFlight();
void controlledPlaneMovement();
void declareEmergency();
void findSafeRoute();
void searchFlightInfo();
void initializeAirspace();
void saveSystemState();
void loadSystemState();

// Save system state to file
void saveSystemState() {
    clearScreen();
    setColor(BRIGHT_CYAN);
    cout << "\n===============================================================\n";
    cout << "              SAVING SYSTEM STATE                           \n";
    cout << "===============================================================\n";
    resetColor();
    
    showLoadingAnimation("Preparing data");
    delay(100);
    showProgressBar(30, "Saving flight registry");
    
    ofstream file("skynet_data.txt");
    if (!file.is_open()) {
        setColor(BRIGHT_RED);
        cout << "\n[ERROR] Cannot create save file.\n";
        resetColor();
        return;
    }
    
    file << "REGISTRY\n";
    registry.saveToFile(file);
    file << "END_REGISTRY\n";
    
    showProgressBar(60, "Saving flight logs");
    delay(100);
    
    file << "LOGS\n";
    logs.saveToFile(file);
    file << "END_LOGS\n";
    
    file.close();
    showProgressBar(100, "Save complete");
    cout << endl;
    setColor(BRIGHT_GREEN);
    cout << "[SUCCESS] System state saved to skynet_data.txt\n";
    resetColor();
    delay(500);
}

// Load system state from file
void loadSystemState() {
    clearScreen();
    setColor(BRIGHT_CYAN);
    cout << "\n===============================================================\n";
    cout << "              LOADING SYSTEM STATE                          \n";
    cout << "===============================================================\n";
    resetColor();
    
    showLoadingAnimation("Searching for save file");
    delay(150);
    
    ifstream file("skynet_data.txt");
    if (!file.is_open()) {
        setColor(BRIGHT_YELLOW);
        cout << "\n[INFO] No save file found. Starting fresh.\n";
        resetColor();
        delay(500);
        return;
    }
    
    showProgressBar(20, "File found");
    delay(100);
    showProgressBar(40, "Reading flight registry");
    
    string section;
    file >> section;
    
    if (section == "REGISTRY") {
        string id, model;
        int fuel, priority, x, y, landed;
        while (file >> id && id != "END_REGISTRY") {
            file >> model >> fuel >> priority >> x >> y >> landed;
            PriorityLevel p = (PriorityLevel)priority;
            Flight* f = new Flight(id, model, fuel, p, x, y);
            f->isLanded = (landed == 1);
            allFlights.push_back(f);
            registry.insert(id, f);
            if (!f->isLanded) {
                landingQueue.insert(f);
            }
        }
    }
    
    showProgressBar(70, "Loading flight logs");
    delay(100);
    
    file >> section;
    if (section == "LOGS") {
        logs.loadFromFile(file);
    }
    
    file.close();
    showProgressBar(100, "Load complete");
    cout << endl;
    setColor(BRIGHT_GREEN);
    cout << "[SUCCESS] System state loaded from skynet_data.txt\n";
    resetColor();
    delay(500);
}

// Initialize airspace with airports and waypoints
void initializeAirspace() {
    int numAirports, numWaypoints;
    string name;
    int x, y;

    setColor(BRIGHT_CYAN);
    cout << "\n===============================================================\n";
    cout << "              AIRSPACE INITIALIZATION                      \n";
    cout << "===============================================================\n";
    resetColor();
    setColor(BRIGHT_YELLOW);
    cout << "Please define your airspace configuration.\n\n";
    resetColor();

    setColor(BRIGHT_GREEN);
    cout << "Enter number of Airports to create (Max " << MAX_NODES << "): ";
    resetColor();
    if (!(cin >> numAirports)) { cin.clear(); cin.ignore(10000, '\n'); numAirports = 0; }
    numAirports = (numAirports > MAX_NODES) ? MAX_NODES : numAirports;

    for (int i = 0; i < numAirports; i++) {
        setColor(BRIGHT_YELLOW);
        cout << "Airport " << i + 1 << " Name: ";
        resetColor();
        cin >> name;
        setColor(BRIGHT_YELLOW);
        cout << "Airport " << i + 1 << " X-Coord (0-" << GRID_WIDTH - 1 << "): ";
        resetColor();
        cin >> x;
        setColor(BRIGHT_YELLOW);
        cout << "Airport " << i + 1 << " Y-Coord (0-" << GRID_HEIGHT - 1 << "): ";
        resetColor();
        cin >> y;
        graph.addNode(name, x, y, true);
    }
    setColor(BRIGHT_GREEN);
    cout << "[SUCCESS] " << numAirports << " Airport(s) created.\n\n";
    resetColor();

    setColor(BRIGHT_CYAN);
    cout << "Enter number of Waypoints to create: ";
    resetColor();
    if (!(cin >> numWaypoints)) { cin.clear(); cin.ignore(10000, '\n'); numWaypoints = 0; }

    for (int i = 0; i < numWaypoints && graph.nodeCount < MAX_NODES; i++) {
        setColor(BRIGHT_YELLOW);
        cout << "Waypoint " << i + 1 << " Name: ";
        resetColor();
        cin >> name;
        setColor(BRIGHT_YELLOW);
        cout << "Waypoint " << i + 1 << " X-Coord (0-" << GRID_WIDTH - 1 << "): ";
        resetColor();
        cin >> x;
        setColor(BRIGHT_YELLOW);
        cout << "Waypoint " << i + 1 << " Y-Coord (0-" << GRID_HEIGHT - 1 << "): ";
        resetColor();
        cin >> y;
        graph.addNode(name, x, y, false);
    }
    setColor(BRIGHT_GREEN);
    cout << "[SUCCESS] " << numWaypoints << " Waypoint(s) created.\n\n";
    resetColor();

    int numEdges;
    setColor(BRIGHT_CYAN);
    cout << "===============================================================\n";
    cout << "              DEFINE FLIGHT PATHS (Edges)                   \n";
    cout << "===============================================================\n";
    resetColor();
    setColor(BRIGHT_YELLOW);
    cout << "Total Nodes available: " << graph.nodeCount << endl;
    resetColor();

    if (graph.nodeCount < 2) {
        setColor(BRIGHT_RED);
        cout << "[ERROR] Not enough nodes to create edges.\n";
        resetColor();
        return;
    }

    setColor(BRIGHT_CYAN);
    cout << "Enter number of directed paths to create: ";
    resetColor();
    if (!(cin >> numEdges)) { cin.clear(); cin.ignore(10000, '\n'); numEdges = 0; }

    for (int i = 0; i < numEdges; i++) {
        string fromName, toName;
        int weight;
        int fromId = -1, toId = -1;

        setColor(BRIGHT_YELLOW);
        cout << "Path " << i + 1 << " (FROM Name): ";
        resetColor();
        cin >> fromName;
        setColor(BRIGHT_YELLOW);
        cout << "Path " << i + 1 << " (TO Name): ";
        resetColor();
        cin >> toName;
        setColor(BRIGHT_YELLOW);
        cout << "Path " << i + 1 << " Weight (Distance in km): ";
        resetColor();
        cin >> weight;

        for (int j = 0; j < graph.nodeCount; j++) {
            if (graph.nodes[j].name == fromName) fromId = graph.nodes[j].id;
            if (graph.nodes[j].name == toName) toId = graph.nodes[j].id;
        }

        if (fromId != -1 && toId != -1) {
            graph.addEdge(fromId, toId, weight);
            setColor(BRIGHT_GREEN);
            cout << "[SUCCESS] Edge: " << fromName << " -> " << toName << " (" << weight << "km) added.\n";
            resetColor();
        } else {
            setColor(BRIGHT_RED);
            cout << "[ERROR] Could not find one or both nodes. Edge not created.\n";
            resetColor();
        }
    }
    setColor(BRIGHT_GREEN);
    cout << "\n[SUCCESS] Airspace setup complete.\n";
    resetColor();
}

// Add new flight to system
void addNewFlight() {
    string id, model;
    int fuel, priorityInput, x, y;

    clearScreen();
    setColor(BRIGHT_GREEN);
    cout << "\n===============================================================\n";
    cout << "              ADD NEW FLIGHT                                 \n";
    cout << "===============================================================\n";
    resetColor();
    
    setColor(BRIGHT_YELLOW);
    cout << "Enter Flight ID (e.g. PK-123): ";
    resetColor();
    cin >> id;

    if (registry.search(id) != nullptr) {
        setColor(BRIGHT_RED);
        cout << "[ERROR] Flight ID already exists!\n";
        resetColor();
        delay(500);
        return;
    }

    setColor(CYAN);
    cout << "Enter Model: ";
    resetColor();
    cin >> model;
    setColor(CYAN);
    cout << "Enter Fuel % (0-100): ";
    resetColor();
    cin >> fuel;
    setColor(CYAN);
    cout << "Enter Priority (1=Critical, 2=High, 3=Med, 4=Low): ";
    resetColor();
    cin >> priorityInput;
    setColor(CYAN);
    cout << "Enter X Coordinate (0-" << GRID_WIDTH - 1 << "): ";
    resetColor();
    cin >> x;
    setColor(CYAN);
    cout << "Enter Y Coordinate (0-" << GRID_HEIGHT - 1 << "): ";
    resetColor();
    cin >> y;

    PriorityLevel p = (PriorityLevel)priorityInput;

    if (fuel < 10 && p > HIGH) {
        setColor(BRIGHT_YELLOW);
        cout << "[WARNING] Fuel low! Priority auto-set to HIGH.\n";
        resetColor();
        p = HIGH;
    }

    showLoadingAnimation("Registering flight");
    delay(150);
    showProgressBar(50, "Adding to registry");
    delay(150);
    showProgressBar(100, "Flight added to system");
    cout << endl;

    Flight* f = new Flight(id, model, fuel, p, x, y);
    allFlights.push_back(f);
    registry.insert(id, f);
    landingQueue.insert(f);
    
    setColor(BRIGHT_GREEN);
    cout << "[SUCCESS] Flight " << id << " added successfully!\n";
    resetColor();
    delay(500);
}

// Move plane with collision check
void controlledPlaneMovement() {
    string id;
    int x, y;
    setColor(CYAN);
    cout << "\n===============================================================\n";
    cout << "              CONTROLLED MOVEMENT (Collision Check)         \n";
    cout << "===============================================================\n";
    resetColor();
    
    setColor(BRIGHT_YELLOW);
    cout << "Enter Flight ID to move: ";
    resetColor();
    cin >> id;
    Flight* f = registry.search(id);

    if (f != nullptr && !f->isLanded) {
        setColor(CYAN);
        cout << "Current Position: (" << f->position.x << ", " << f->position.y << ")" << endl;
        cout << "Enter NEW X Coordinate (0-" << GRID_WIDTH - 1 << "): ";
        resetColor();
        cin >> x;
        setColor(CYAN);
        cout << "Enter NEW Y Coordinate (0-" << GRID_HEIGHT - 1 << "): ";
        resetColor();
        cin >> y;
        graph.updatePlanePosition(f, x, y);
    } else {
        setColor(BRIGHT_RED);
        cout << "[ERROR] Invalid flight ID or flight is already landed.\n";
        resetColor();
    }
}

// Declare emergency for a flight
void declareEmergency() {
    string id;
    clearScreen();
    setColor(BRIGHT_RED);
    cout << "\n===============================================================\n";
    cout << "              DECLARE EMERGENCY                              \n";
    cout << "===============================================================\n";
    resetColor();
    
    setColor(BRIGHT_YELLOW);
    cout << "Enter Flight ID for Emergency Priority: ";
    resetColor();
    cin >> id;
    Flight* f = registry.search(id);

    if (f != nullptr && !f->isLanded) {
        setColor(BRIGHT_RED);
        animateText("\n[ALERT] Emergency declared for flight " + id + "!\n", 20);
        showLoadingAnimation("Updating priority queue");
        delay(200);
        showProgressBar(50, "Reorganizing landing queue");
        delay(200);
        showProgressBar(100, "Emergency priority set");
        cout << endl;
        
        landingQueue.updatePriority(id);
        f->priority = CRITICAL;
        logs.addLog(id, "EMERGENCY");
        
        setColor(BRIGHT_RED);
        cout << "[SUCCESS] Flight " << id << " priority set to CRITICAL!\n";
        resetColor();
        delay(500);
    } else {
        setColor(BRIGHT_RED);
        cout << "[ERROR] Flight not found or is already landed.\n";
        resetColor();
    }
}

// Find safe route using Dijkstra's algorithm
void findSafeRoute() {
    string id;
    setColor(BRIGHT_CYAN);
    cout << "\n===============================================================\n";
    cout << "              FIND SAFE ROUTE (Dijkstra's Algorithm)        \n";
    cout << "===============================================================\n";
    resetColor();
    
    setColor(BRIGHT_YELLOW);
    cout << "Enter Flight ID to calculate route: ";
    resetColor();
    cin >> id;
    Flight* f = registry.search(id);

    if (f != nullptr && !f->isLanded) {
        if (graph.nodeCount == 0) {
            setColor(BRIGHT_RED);
            cout << "[ERROR] Airspace graph is empty. Cannot calculate route.\n";
            resetColor();
        } else {
            graph.findShortestPath(f->position);
        }
    } else {
        setColor(BRIGHT_RED);
        cout << "[ERROR] Invalid flight ID or flight is already landed.\n";
        resetColor();
    }
}

// Search flight information using hash table
void searchFlightInfo() {
    string id;
    clearScreen();
    setColor(MAGENTA);
    cout << "\n===============================================================\n";
    cout << "              SEARCH FLIGHT (Hash Table O(1))               \n";
    cout << "===============================================================\n";
    resetColor();
    
    setColor(BRIGHT_YELLOW);
    cout << "Enter Flight ID to search: ";
    resetColor();
    cin >> id;
    
    showLoadingAnimation("Searching registry");
    delay(100);
    
    Flight* f = registry.search(id);

    if (f != nullptr) {
        setColor(MAGENTA);
        cout << "\n===============================================================\n";
        cout << "              FLIGHT INFORMATION                           \n";
        cout << "===============================================================\n";
        resetColor();
        setColor(BRIGHT_YELLOW);
        cout << "Flight ID: ";
        resetColor();
        cout << f->id << endl;
        setColor(BRIGHT_YELLOW);
        cout << "Model: ";
        resetColor();
        cout << f->model << endl;
        setColor(BRIGHT_YELLOW);
        cout << "Fuel Level: ";
        if (f->fuelLevel < 10) setColor(BRIGHT_RED);
        else if (f->fuelLevel < 30) setColor(YELLOW);
        else setColor(BRIGHT_GREEN);
        cout << f->fuelLevel << "%" << endl;
        resetColor();
        setColor(BRIGHT_YELLOW);
        cout << "Priority: ";
        resetColor();
        cout << f->priority << endl;
        setColor(BRIGHT_YELLOW);
        cout << "Position: ";
        resetColor();
        cout << "(" << f->position.x << ", " << f->position.y << ")" << endl;
        setColor(BRIGHT_YELLOW);
        cout << "Status: ";
        resetColor();
        if (f->isLanded) {
            setColor(BRIGHT_GREEN);
            cout << "LANDED";
        } else {
            setColor(BRIGHT_CYAN);
            cout << "IN FLIGHT";
        }
        resetColor();
        cout << endl;
    } else {
        setColor(BRIGHT_RED);
        cout << "[ERROR] Flight " << id << " not found in the registry.\n";
        resetColor();
    }
}

// Main function
int main() {
    clearScreen();
    
    // Animated title
    setColor(BRIGHT_CYAN);
    animateText("\n===============================================================\n", 5);
    animateText("                                                               \n", 2);
    setColor(BRIGHT_YELLOW);
    animateText("          SKYNET AIR TRAFFIC CONTROL SIMULATOR                \n", 10);
    setColor(BRIGHT_CYAN);
    animateText("                                                               \n", 2);
  
    setColor(BRIGHT_CYAN);
    animateText("                                                               \n", 2);
    animateText("===============================================================\n", 5);
    resetColor();
    
    delay(300);
    
    setColor(BRIGHT_YELLOW);
    cout << "\nWould you like to load previous system state? (y/n): ";
    resetColor();
    char loadChoice;
    cin >> loadChoice;
    if (loadChoice == 'y' || loadChoice == 'Y') {
        loadSystemState();
    } else {
        initializeAirspace();
    }

    setColor(BRIGHT_GREEN);
    cout << "\nPress Enter to start the SkyNet ATC Simulator...";
    resetColor();
    cin.ignore();
    cin.get();

    int choice = -1;

    while (choice != 0) {
        // Refresh radar and display current status
        graph.clearGrid();
        FlightListNode* curr = allFlights.head;
        while (curr != nullptr) {
            if (curr->data->isLanded == false) {
                graph.updatePlanePosition(curr->data, curr->data->position.x, curr->data->position.y);
            }
            curr = curr->next;
        }

        graph.displayRadar();
        landingQueue.printNext();

        // Main menu
        setColor(BRIGHT_CYAN);
        cout << "\n===============================================================\n";
        cout << "              SKYNET ATC MAIN MENU                           \n";
        cout << "===============================================================\n";
        resetColor();
        setColor(BRIGHT_GREEN);
        cout << "[1] Add New Flight\n";
        resetColor();
        setColor(BRIGHT_YELLOW);
        cout << "[2] Land Next Plane\n";
        resetColor();
        setColor(BRIGHT_RED);
        cout << "[3] Declare Emergency\n";
        resetColor();
        setColor(CYAN);
        cout << "[4] Controlled Movement\n";
        resetColor();
        setColor(BRIGHT_CYAN);
        cout << "[5] Find Safe Route\n";
        resetColor();
        setColor(MAGENTA);
        cout << "[6] Search Flight Info\n";
        resetColor();
        setColor(YELLOW);
        cout << "[7] View Logs\n";
        resetColor();
        setColor(BRIGHT_CYAN);
        cout << "[8] Save System State\n";
        cout << "[9] Load System State\n";
        resetColor();
        setColor(GRAY);
        cout << "[0] Exit\n";
        resetColor();
        setColor(BRIGHT_YELLOW);
        cout << "\nEnter your choice: ";
        resetColor();

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            choice = -1;
            continue;
        }

        if (choice == 1) addNewFlight();
        else if (choice == 2) {
            Flight* f = landingQueue.extractMin();
            if (f != nullptr) {
                clearScreen();
                setColor(BRIGHT_GREEN);
                cout << "\n===============================================================\n";
                cout << "              LANDING IN PROGRESS                             \n";
                cout << "===============================================================\n";
                resetColor();
                
                showLoadingAnimation("Clearing runway");
                delay(200);
                showProgressBar(30, "Flight " + f->id + " approaching");
                delay(200);
                showProgressBar(60, "Touchdown sequence");
                delay(200);
                showProgressBar(90, "Clearing runway");
                delay(200);
                showProgressBar(100, "Landing complete");
                cout << endl;
                
                f->isLanded = true;
                logs.addLog(f->id, "Landed Safely");
                setColor(BRIGHT_GREEN);
                cout << "\n===============================================================\n";
                cout << "              LANDING SUCCESSFUL                               \n";
                cout << "===============================================================\n";
                cout << "[SUCCESS] Flight " << f->id << " has landed and cleared from radar.\n";
                resetColor();
                delay(800);
            } else {
                setColor(BRIGHT_RED);
                cout << "[ERROR] No flights currently in the landing queue.\n";
                resetColor();
            }
        }
        else if (choice == 3) declareEmergency();
        else if (choice == 4) controlledPlaneMovement();
        else if (choice == 5) findSafeRoute();
        else if (choice == 6) searchFlightInfo();
        else if (choice == 7) logs.printReport();
        else if (choice == 8) saveSystemState();
        else if (choice == 9) loadSystemState();

        if (choice != 0) {
            setColor(BRIGHT_CYAN);
            cout << "\nPress Enter to continue...";
            resetColor();
            cin.ignore();
            cin.get();
        }
    }

    // Clean up all dynamically allocated Flight objects
    FlightListNode* current = allFlights.head;
    while (current != nullptr) {
        Flight* flightToDelete = current->data;
        FlightListNode* nextNode = current->next;
        delete flightToDelete;
        current = nextNode;
    }

    return 0;
}

