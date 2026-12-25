#include "CourierDelivery.h"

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

void initGraph(MapGraph &G) {
    G.firstVertex = nullptr;
}

adrVertex createVertex(string locId) {
    adrVertex v = new MapVertex;
    v->locId = locId;
    v->firstEdge = nullptr;
    v->next = nullptr;
    return v;
}

void addVertex(MapGraph &G, adrVertex v) {
    if (v == nullptr || searchVertex(G, v->locId) != nullptr) return;
    if (G.firstVertex == nullptr) {
        G.firstVertex = v;
    } else {
        adrVertex curr = G.firstVertex;
        while (curr->next != nullptr) {
            curr = curr->next;
        }
        curr->next = v;
    }
}

adrEdge createEdge(string destId, int cost) {
    adrEdge e = new RouteEdge;
    e->destId = destId;
    e->cost = cost;
    e->next = nullptr;
    return e;
}

void addEdge(MapGraph &G, string srcId, string destId, int cost) {
    adrVertex src = searchVertex(G, srcId);
    adrVertex dst = searchVertex(G, destId);
    if (src == nullptr || dst == nullptr) return;

    adrEdge curr = src->firstEdge;
    while (curr != nullptr) {
        if (curr->destId == destId) {
            curr->cost = cost;
            return;
        }
        curr = curr->next;
    }

    adrEdge newEdge = createEdge(destId, cost);
    if (src->firstEdge == nullptr) {
        src->firstEdge = newEdge;
    } else {
        adrEdge tail = src->firstEdge;
        while (tail->next != nullptr) {
            tail = tail->next;
        }
        tail->next = newEdge;
    }
}

adrVertex searchVertex(MapGraph G, string locId) {
    adrVertex curr = G.firstVertex;
    while (curr != nullptr) {
        if (curr->locId == locId) {
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}

void setupDefaultMap(MapGraph &G) {
    addVertex(G, createVertex("Fountain"));
    addVertex(G, createVertex("MidLane"));
    addVertex(G, createVertex("TopLane"));
    addVertex(G, createVertex("BotLane"));
    addVertex(G, createVertex("Jungle"));

    addEdge(G, "Fountain", "MidLane", 10);
    addEdge(G, "Fountain", "TopLane", 18);
    addEdge(G, "Fountain", "BotLane", 18);
    addEdge(G, "MidLane", "TopLane", 12);
    addEdge(G, "MidLane", "BotLane", 12);
    addEdge(G, "MidLane", "Jungle", 8);
    addEdge(G, "TopLane", "Jungle", 9);
    addEdge(G, "BotLane", "Jungle", 11);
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

void displayGraph(MapGraph G) {
    if (G.firstVertex == nullptr) {
        cout << "[Graf peta kosong]\n";
        return;
    }
    cout << "\nPeta Lokasi & Jalur Courier (Graph) \n";
    adrVertex v = G.firstVertex;
    while (v != nullptr) {
        cout << "Lokasi [" << v->locId << "] -> ";
        adrEdge e = v->firstEdge;
        if (e == nullptr) {
            cout << "tidak ada jalur keluar";
        }
        while (e != nullptr) {
            cout << "(" << e->destId << ", waktu: " << e->cost << "s)";
            if (e->next != nullptr) cout << ", ";
            e = e->next;
        }
        cout << "\n";
        v = v->next;
    }
}

void dispatchNextDelivery(DeliveryQueue &Q, MapGraph G) {
    if (isEmptyQueue(Q)) {
        cout << "Tidak ada permintaan pengiriman pada antrean.\n";
        return;
    }

    adrRequest req = dequeueRequest(Q);
    adrVertex destNode = searchVertex(G, req->destination);

    cout << "\nMemproses Pengiriman ID #" << req->reqId << " \n";
    cout << "Hero: " << req->heroName << " | Item: " << req->itemName
         << " | Tujuan: " << req->destination << "\n";

    if (destNode == nullptr) {
        cout << "Gagal: Lokasi tujuan '" << req->destination << "' tidak ditemukan di peta.\n";
    } else {
        findShortestRoute(G, "Fountain", req->destination);
        cout << "Status: Item '" << req->itemName << "' berhasil diantar ke "
             << req->heroName << " di " << req->destination << "!\n";
    }

    delete req;
}

void findShortestRoute(MapGraph G, string startId, string goalId) {
    // Menghitung simpul pada graf secara manual
    int n = 0;
    adrVertex v = G.firstVertex;
    while (v != nullptr) {
        n++;
        v = v->next;
    }

    if (n == 0 || searchVertex(G, startId) == nullptr || searchVertex(G, goalId) == nullptr) {
        cout << "Rute tidak dapat dihitung.\n";
        return;
    }

    string* nodes = new string[n];
    int* dist = new int[n];
    bool* visited = new bool[n];
    int* parent = new int[n];

    const int INF = 1000000000;
    int idx = 0, startIdx = -1, goalIdx = -1;

    v = G.firstVertex;
    while (v != nullptr) {
        nodes[idx] = v->locId;
        dist[idx] = INF;
        visited[idx] = false;
        parent[idx] = -1;
        if (v->locId == startId) startIdx = idx;
        if (v->locId == goalId) goalIdx = idx;
        idx++;
        v = v->next;
    }

    dist[startIdx] = 0;

    for (int step = 0; step < n; step++) {
        int u = -1;
        int minDist = INF;
        for (int i = 0; i < n; i++) {
            if (!visited[i] && dist[i] < minDist) {
                minDist = dist[i];
                u = i;
            }
        }
        if (u == -1 || u == goalIdx) break;
        visited[u] = true;

        adrVertex uVert = searchVertex(G, nodes[u]);
        adrEdge e = uVert->firstEdge;
        while (e != nullptr) {
            int wIdx = -1;
            for (int j = 0; j < n; j++) {
                if (nodes[j] == e->destId) {
                    wIdx = j;
                    break;
                }
            }
            if (wIdx != -1 && !visited[wIdx] && dist[u] + e->cost < dist[wIdx]) {
                dist[wIdx] = dist[u] + e->cost;
                parent[wIdx] = u;
            }
            e = e->next;
        }
    }

    if (dist[goalIdx] == INF) {
        cout << "Tidak ada jalur dari " << startId << " ke " << goalId << ".\n";
    } else {
        string* path = new string[n];
        int pLen = 0;
        for (int curr = goalIdx; curr != -1; curr = parent[curr]) {
            path[pLen++] = nodes[curr];
        }
        cout << "Jalur tercepat (" << dist[goalIdx] << "s): ";
        for (int i = pLen - 1; i >= 0; i--) {
            cout << path[i];
            if (i > 0) cout << " -> ";
        }
        cout << "\n";
        delete[] path;
    }

    delete[] nodes;
    delete[] dist;
    delete[] visited;
    delete[] parent;
}
