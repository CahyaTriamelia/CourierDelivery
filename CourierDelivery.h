#ifndef COURIER_H
#define COURIER_H

#include <iostream>
#include <string>
using namespace std;

// Struktur Data Linier - Queue Permintaan Pengiriman
typedef struct DeliveryRequest* adrRequest;

struct DeliveryRequest {
    int reqId;
    string heroName;
    string itemName;
    string destination;
    adrRequest next;
};

struct DeliveryQueue {
    adrRequest front;
    adrRequest rear;
};

// Struktur Data Nonlinier: Graph Peta Lokasi & Jalur
typedef struct MapVertex* adrVertex;
typedef struct RouteEdge* adrEdge;

struct RouteEdge {
    string destId;
    int cost;
    adrEdge next;
};

struct MapVertex {
    string locId;
    adrEdge firstEdge;
    adrVertex next;
};

struct MapGraph {
    adrVertex firstVertex;
};

// Primitif Queue
void initQueue(DeliveryQueue &Q);
bool isEmptyQueue(DeliveryQueue Q);
adrRequest createRequest(int id, string hero, string item, string dest);
void enqueueRequest(DeliveryQueue &Q, adrRequest req);
adrRequest dequeueRequest(DeliveryQueue &Q);

// Primitif Graph
void initGraph(MapGraph &G);
adrVertex createVertex(string locId);
void addVertex(MapGraph &G, adrVertex v);
adrEdge createEdge(string destId, int cost);
void addEdge(MapGraph &G, string srcId, string destId, int cost);
adrVertex searchVertex(MapGraph G, string locId);

// Subprogram Mekanik & Fitur Utama
void setupDefaultMap(MapGraph &G);
void displayQueue(DeliveryQueue Q);
adrRequest searchRequestById(DeliveryQueue Q, int id);
bool cancelRequestById(DeliveryQueue &Q, int id);
void displayGraph(MapGraph G);
void dispatchNextDelivery(DeliveryQueue &Q, MapGraph G);
void findShortestRoute(MapGraph G, string startId, string goalId);

#endif
