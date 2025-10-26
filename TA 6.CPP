#include <iostream>
#include <string>
using namespace std;

const int SIZE = 10; 

struct Barang {
    int kode;   
    string nama;
    string deskripsi;
    bool status;
};

int hashFunction(int key) {
    return key % SIZE;
}

void initTable(Barang rak[]) {
    for (int i = 0; i < SIZE; i++) {
        rak[i].status = false;
        rak[i].kode = 0;
        rak[i].nama = "";
        rak[i].deskripsi = "";
    }
}

void insert(Barang rak[], int kode, string nama, string deskripsi) {
    int index = hashFunction(kode);
    int awal = index;

    while (rak[index].status) {
        index = (index + 1) % SIZE;
        if (index == awal) {
            cout << "Rak gudang penuh, tidak bisa menambahkan barang baru!\n";
            return;
        }
    }

    rak[index].kode = kode;
    rak[index].nama = nama;
    rak[index].deskripsi = deskripsi;
    rak[index].status = true;
    cout << "Barang '" << nama << "' berhasil disimpan pada rak ke-" << index << endl;
}

int search(Barang rak[], int kode) {
    int index = hashFunction(kode);
    int awal = index;

    while (rak[index].status) {
        if (rak[index].kode == kode)
            return index; 
        index = (index + 1) % SIZE;
        if (index == awal)
            break;
    }
    return -1; 
}

void removeKey(Barang rak[], int kode) {
    int index = search(rak, kode);
    if (index == -1) {
        cout << "Barang dengan kode " << kode << " tidak ditemukan!\n";
        return;
    }
    rak[index].status = false;
    cout << "Barang dengan kode " << kode << " telah dikeluarkan dari rak ke-" << index << endl;
}

void display(Barang rak[]) {
    cout << "\nIsi Rak Gudang:\n";
    for (int i = 0; i < SIZE; i++) {
        cout << "Rak " << i << ": ";
        if (rak[i].status) {
            cout << "Kode = " << rak[i].kode
                 << ", Nama = " << rak[i].nama
                 << ", Deskripsi = " << rak[i].deskripsi << endl;
        } else {
            cout << "Kosong\n";
        }
    }
}

int main() {
    Barang rak[SIZE];
    initTable(rak);

    insert(rak, 101, "Kotak Paku", "Berisi paku baja ukuran kecil");
    insert(rak, 202, "Kaleng Cat", "Cat warna biru untuk tembok");
    insert(rak, 303, "Obeng Set", "Peralatan bengkel 10 pcs");
    insert(rak, 404, "Kunci Inggris", "Alat untuk membuka baut besar");

    cout << "\n=== Sebelum Penghapusan Barang ===";
    display(rak);

    removeKey(rak, 202);

    cout << "\n=== Setelah Penghapusan Barang ===";
    display(rak);

    return 0;
}
