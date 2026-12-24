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

// Primitif Queue
void initQueue(DeliveryQueue &Q);
bool isEmptyQueue(DeliveryQueue Q);
adrRequest createRequest(int id, string hero, string item, string dest);
void enqueueRequest(DeliveryQueue &Q, adrRequest req);
adrRequest dequeueRequest(DeliveryQueue &Q);

// Subprogram Mekanik & Fitur Utama
void displayQueue(DeliveryQueue Q);
adrRequest searchRequestById(DeliveryQueue Q, int id);
bool cancelRequestById(DeliveryQueue &Q, int id);

#endif
