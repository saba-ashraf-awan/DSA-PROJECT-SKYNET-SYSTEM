#include "linkedlist.h"
#include "headers.h"

// Destructor - clean up all nodes
AdjacencyList::~AdjacencyList() {
    EdgeListNode* current = head;
    while (current != nullptr) {
        EdgeListNode* next = current->next;
        delete current;
        current = next;
    }
}

// Add edge to the end of list
void AdjacencyList::push_back(Edge val) {
    EdgeListNode* newNode = new EdgeListNode(val);
    if (head == nullptr) {
        head = newNode;
    } else {
        EdgeListNode* temp = head;
        while (temp->next != nullptr) temp = temp->next;
        temp->next = newNode;
    }
}

// Destructor - clean up all nodes
FlightList::~FlightList() {
    FlightListNode* current = head;
    while (current != nullptr) {
        FlightListNode* next = current->next;
        delete current;
        current = next;
    }
}

// FlightListNode constructor
FlightListNode::FlightListNode(Flight* val) : data(val), next(nullptr) {}

// Add flight to the end of list
void FlightList::push_back(Flight* val) {
    FlightListNode* newNode = new FlightListNode(val);
    if (head == nullptr) {
        head = newNode;
    } else {
        FlightListNode* temp = head;
        while (temp->next != nullptr) temp = temp->next;
        temp->next = newNode;
    }
}

