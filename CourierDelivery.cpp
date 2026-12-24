#include "courier.h"

void initQueue(DeliveryQueue &Q) {
    Q.front = nullptr;
    Q.rear = nullptr;
}

bool isEmptyQueue(DeliveryQueue Q) {
    return (Q.front == nullptr);
}

adrRequest createRequest(int id, string hero, string item, string dest) {
    adrRequest p = new DeliveryRequest;
    p->reqId = id;
    p->heroName = hero;
    p->itemName = item;
    p->destination = dest;
    p->next = nullptr;
    return p;
}

void enqueueRequest(DeliveryQueue &Q, adrRequest req) {
    if (req == nullptr) return;
    req->next = nullptr;
    if (isEmptyQueue(Q)) {
        Q.front = req;
        Q.rear = req;
    } else {
        Q.rear->next = req;
        Q.rear = req;
    }
}

adrRequest dequeueRequest(DeliveryQueue &Q) {
    if (isEmptyQueue(Q)) return nullptr;
    adrRequest temp = Q.front;
    Q.front = Q.front->next;
    if (Q.front == nullptr) {
        Q.rear = nullptr;
    }
    temp->next = nullptr;
    return temp;
}

void displayQueue(DeliveryQueue Q) {
    if (isEmptyQueue(Q)) {
        cout << "[Antrean kosong - tidak ada permintaan pengiriman]\n";
        return;
    }
    cout << "\nAntrean Courier Delivery (Front -> Rear) \n";
    adrRequest curr = Q.front;
    int no = 1;
    while (curr != nullptr) {
        cout << no++ << ". [ID: " << curr->reqId << "] "
             << "Hero: " << curr->heroName
             << " | Item: " << curr->itemName
             << " | Tujuan: " << curr->destination << "\n";
        curr = curr->next;
    }
}

adrRequest searchRequestById(DeliveryQueue Q, int id) {
    adrRequest curr = Q.front;
    while (curr != nullptr) {
        if (curr->reqId == id) {
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}

bool cancelRequestById(DeliveryQueue &Q, int id) {
    if (isEmptyQueue(Q)) return false;

    adrRequest curr = Q.front;
    adrRequest prev = nullptr;

    while (curr != nullptr && curr->reqId != id) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == nullptr) return false;

    if (curr == Q.front) {
        Q.front = curr->next;
        if (Q.front == nullptr) {
            Q.rear = nullptr;
        }
    } else if (curr == Q.rear) {
        prev->next = nullptr;
        Q.rear = prev;
    } else {
        prev->next = curr->next;
    }

    delete curr;
    return true;
}
