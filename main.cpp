#include "CourierDelivery.h"

int main() {
    DeliveryQueue Q;
    MapGraph G;

    initQueue(Q);
    initGraph(G);
    setupDefaultMap(G);

    enqueueRequest(Q, createRequest(1, "Invoker", "Boots of Travel", "MidLane"));
    enqueueRequest(Q, createRequest(2, "Phantom Assassin", "Desolator", "BotLane"));

    int choice = -1;
    int nextId = 3;

    while (choice != 0) {
        cout << "\n------ Simulasi Courier Delivery DOTA 2 ------\n";
        cout << "\n1. Tambah Permintaan Pengiriman (Enqueue)\n";
        cout << "2. Proses Pengiriman Terdepan (Dequeue)\n";
        cout << "3. Lihat Antrean Pengiriman\n";
        cout << "4. Cari Permintaan Berdasarkan ID\n";
        cout << "5. Batalkan Permintaan Berdasarkan ID\n";
        cout << "6. Lihat Peta Lokasi & Jalur (Graph)\n";
        cout << "7. Tambah Jalur Baru Pada Peta\n";
        cout << "8. Cari Jalur Tercepat Antar Lokasi\n";
        cout << "0. Keluar\n";
        cout << "\n----------------------------------------------\n";
        cout << "\nPilih menu: ";
        cin >> choice;

        if (choice == 1) {
            string hero, item, dest;
            cout << "Nama Hero: ";
            cin.ignore();
            getline(cin, hero);
            cout << "Nama Item: ";
            getline(cin, item);
            cout << "Lokasi Tujuan (Fountain/MidLane/TopLane/BotLane/Jungle): ";
            getline(cin, dest);
            enqueueRequest(Q, createRequest(nextId++, hero, item, dest));
            cout << "Permintaan pengiriman berhasil masuk antrean.\n";
        } else if (choice == 2) {
            dispatchNextDelivery(Q, G);
        } else if (choice == 3) {
            displayQueue(Q);
        } else if (choice == 4) {
            int id;
            cout << "Masukkan ID Permintaan: ";
            cin >> id;
            adrRequest found = searchRequestById(Q, id);
            if (found != nullptr) {
                cout << "Ditemukan -> ID: " << found->reqId
                     << ", Hero: " << found->heroName
                     << ", Item: " << found->itemName
                     << ", Tujuan: " << found->destination << "\n";
            } else {
                cout << "Permintaan dengan ID " << id << " tidak ditemukan.\n";
            }
        } else if (choice == 5) {
            int id;
            cout << "Masukkan ID Permintaan yang dibatalkan: ";
            cin >> id;
            if (cancelRequestById(Q, id)) {
                cout << "Permintaan ID #" << id << " berhasil dibatalkan.\n";
            } else {
                cout << "Permintaan ID #" << id << " tidak ditemukan.\n";
            }
        } else if (choice == 6) {
            displayGraph(G);
        } else if (choice == 7) {
            string src, dst;
            int cost;
            cout << "Lokasi Asal: ";
            cin >> src;
            cout << "Lokasi Tujuan: ";
            cin >> dst;
            cout << "Waktu/Jarak (detik): ";
            cin >> cost;
            addEdge(G, src, dst, cost);
            cout << "Jalur berhasil ditambahkan/diperbarui.\n";
        } else if (choice == 8) {
            string startLoc, goalLoc;
            cout << "Lokasi Awal: ";
            cin >> startLoc;
            cout << "Lokasi Tujuan: ";
            cin >> goalLoc;
            findShortestRoute(G, startLoc, goalLoc);
        } else if (choice == 0) {
            cout << "Program selesai.\n";
        } else {
            cout << "Pilihan tidak valid.\n";
        }
    }

    return 0;
}
