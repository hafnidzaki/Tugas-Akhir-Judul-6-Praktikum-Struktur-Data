#include <iostream>
#include <string>
using namespace std;

const int SIZE = 15;
enum Slot { EMPTY, FILLED, DELETED };

struct Order {
    int id; string menu; double harga; Slot state = EMPTY;
};

int hashFunc(int key) { return key % SIZE; }

bool insert(Order t[], int id, string menu, double harga) {
    int idx = hashFunc(id);
    int firstDeleted = -1;

    for (int step = 0; step < SIZE; ++step) {
        int pos = (idx + step) % SIZE;

        if (t[pos].state == FILLED) {
            if (t[pos].id == id) {
                t[pos].menu = menu;
                t[pos].harga = harga;
                return true;
            }
        } 
        else if (t[pos].state == DELETED) {
            if (firstDeleted == -1) firstDeleted = pos;
        } 
        else { 
            if (firstDeleted != -1) pos = firstDeleted;
            t[pos] = {id, menu, harga, FILLED};
            return true;
        }
    }

    if (firstDeleted != -1) { 
        t[firstDeleted] = {id, menu, harga, FILLED};
        return true;
    }

    return false; 
}

Order* search(Order t[], int id) {
    int idx = hashFunc(id);
    for (int i = 0; i < SIZE; ++i) {
        int pos = (idx + i) % SIZE;
        if (t[pos].state == EMPTY) return nullptr;
        if (t[pos].state == FILLED && t[pos].id == id)
            return &t[pos];
    }
    return nullptr;
}

bool remove(Order t[], int id) {
    Order* o = search(t, id);
    if (!o) return false;
    o->state = DELETED;
    return true;
}

void show(Order t[]) {
    cout << "\n--- DAFTAR PESANAN ---\n";
    for (int i = 0; i < SIZE; ++i) {
        cout << i << ". ";
        if (t[i].state == EMPTY) cout << "EMPTY\n";
        else if (t[i].state == DELETED) cout << "DELETED\n";
        else cout << "ID:" << t[i].id << " | " << t[i].menu << " | Rp" << t[i].harga << endl;
    }
}

int main() {
    Order t[SIZE]; int ch, id; string menu; double harga;

    do {
        cout << "\n1.Tambah/Update 2.Cari 3.Hapus 4.Lihat 5.Keluar\nPilih: ";
        cin >> ch;

        if (ch == 1) {
            cout << "ID: "; cin >> id;
            cin.ignore(); cout << "Menu: "; getline(cin, menu);
            cout << "Harga: "; cin >> harga;
            cout << (insert(t, id, menu, harga) ? "Data disimpan.\n" : "Tabel penuh.\n");
        }
        else if (ch == 2) {
            cout << "ID: "; cin >> id;
            Order* o = search(t, id);
            if (o) cout << "Ditemukan: " << o->menu << " (Rp" << o->harga << ")\n";
            else cout << "Tidak ditemukan.\n";
        }
        else if (ch == 3) {
            cout << "ID: "; cin >> id;
            cout << (remove(t, id) ? "Data dihapus.\n" : "Tidak ditemukan.\n");
        }
        else if (ch == 4) show(t);

    } while (ch != 5);

    cout << "Program selesai.\n";
    return 0;
}
