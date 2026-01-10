#ifndef HEAP_H
#define HEAP_H

#include "headers.h"
#include "utils.h"

// Min-Heap for landing priority - Module B
class LandingHeap {
private:
    Flight* heap[100];
    int count;
    
    void swapFlights(int i, int j);
    bool isMoreUrgent(Flight* a, Flight* b);

public:
    LandingHeap();
    void insert(Flight* f);
    Flight* extractMin();
    void updatePriority(string flightId);
    void printNext();
};

#endif

