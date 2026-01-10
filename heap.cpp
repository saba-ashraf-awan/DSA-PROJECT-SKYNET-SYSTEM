#include "heap.h"
#include "headers.h"

// Constructor
LandingHeap::LandingHeap() {
    count = 0;
}

// Swap two flights in heap
void LandingHeap::swapFlights(int i, int j) {
    Flight* temp = heap[i];
    heap[i] = heap[j];
    heap[j] = temp;
}

// Check if flight a is more urgent than flight b
bool LandingHeap::isMoreUrgent(Flight* a, Flight* b) {
    if (a->priority != b->priority)
        return a->priority < b->priority;
    return a->fuelLevel < b->fuelLevel;
}

// Insert flight into heap - Module B
void LandingHeap::insert(Flight* f) {
    if (count >= 100) {
        setColor(BRIGHT_RED);
        cout << "[WARNING] Landing queue full.\n";
        resetColor();
        return;
    }
    heap[count] = f;
    int current = count;
    count++;

    // Heapify up
    while (current > 0) {
        int parent = (current - 1) / 2;
        if (isMoreUrgent(heap[current], heap[parent])) {
            swapFlights(current, parent);
            current = parent;
        } else {
            break;
        }
    }
    setColor(BRIGHT_GREEN);
    cout << "[SUCCESS] Flight " << f->id << " added to landing queue.\n";
    resetColor();
}

// Extract minimum priority flight - Module B
Flight* LandingHeap::extractMin() {
    if (count == 0) return nullptr;
    Flight* min = heap[0];
    count--;
    heap[0] = heap[count];
    int current = 0;

    // Heapify down
    while (true) {
        int left = 2 * current + 1;
        int right = 2 * current + 2;
        int smallest = current;

        if (left < count && isMoreUrgent(heap[left], heap[smallest])) {
            smallest = left;
        }
        if (right < count && isMoreUrgent(heap[right], heap[smallest])) {
            smallest = right;
        }

        if (smallest != current) {
            swapFlights(current, smallest);
            current = smallest;
        } else {
            break;
        }
    }
    return min;
}

// Update priority (DecreaseKey) - Module B
void LandingHeap::updatePriority(string flightId) {
    for (int i = 0; i < count; i++) {
        if (heap[i]->id == flightId) {
            if (heap[i]->priority == CRITICAL) {
                setColor(BRIGHT_YELLOW);
                cout << "[INFO] Flight " << flightId << " is already CRITICAL.\n";
                resetColor();
                return;
            }
            heap[i]->priority = CRITICAL;

            // Heapify up after priority change
            int current = i;
            while (current > 0) {
                int parent = (current - 1) / 2;
                if (isMoreUrgent(heap[current], heap[parent])) {
                    swapFlights(current, parent);
                    current = parent;
                } else {
                    break;
                }
            }
            setColor(BRIGHT_RED);
            cout << "[EMERGENCY] Flight " << flightId << " priority set to CRITICAL (1).\n";
            resetColor();
            return;
        }
    }
    setColor(BRIGHT_RED);
    cout << "[ERROR] Flight not found in queue.\n";
    resetColor();
}

// Print next flight to land
void LandingHeap::printNext() {
    setColor(BRIGHT_MAGENTA);
    cout << "\n===============================================================\n";
    cout << "              LANDING QUEUE STATUS                          \n";
    cout << "===============================================================\n";
    resetColor();
    if (count == 0) {
        setColor(GRAY);
        cout << "Landing Queue is Empty - No flights waiting to land\n";
    } else {
        setColor(BRIGHT_YELLOW);
        cout << "Next to Land: ";
        setColor(BRIGHT_RED);
        cout << heap[0]->id;
        resetColor();
        cout << " (Priority: " << heap[0]->priority << ", Fuel: " << heap[0]->fuelLevel << "%)\n";
    }
    resetColor();
}

