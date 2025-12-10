#ifndef GLOBALS_H
#define GLOBALS_H

#include "headers.h"
#include "graph.h"
#include "heap.h"
#include "hashtable.h"
#include "avltree.h"
#include "linkedlist.h"

// External declarations - defined in globals.cpp
extern AirspaceGraph graph;
extern LandingHeap landingQueue;
extern FlightRegistry registry;
extern FlightLogTree logs;
extern FlightList allFlights;

#endif

