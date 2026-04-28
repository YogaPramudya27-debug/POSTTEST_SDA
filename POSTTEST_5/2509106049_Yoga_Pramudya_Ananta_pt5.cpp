#include <iostream>
#include <string>
using namespace std;

struct BarangNode {
    string namaBarang;
    int stok;
    BarangNode* next;

    // Constructor
    BarangNode(string nama, int jumlah) {
        namaBarang = nama;
        stok = jumlah;
        next = nullptr;
    }
};

// Fungsi menambah data di akhir (circular)
BarangNode* tambahBarang(BarangNode* head, string nama, int jumlah) {
    BarangNode* newNode = new BarangNode(nama, jumlah);

    // Jika list kosong
    if (head == nullptr) {
        newNode->next = newNode; // menunjuk ke dirinya sendiri
        return newNode;
    }

    // Cari node terakhir
    BarangNode* temp = head;
    while (temp->next != head) {
        temp = temp->next;
    }

    temp->next = newNode;
    newNode->next = head;

    return head;
}

// Fungsi menampilkan data
void tampilkanStokSembako(BarangNode* head) {

    // Jika data kosong
    if (head == nullptr) {
        cout << "Gudang kosong." << endl;
        return;
    }

    // Pointer bantu
    BarangNode* temp = head;

    // Traversal circular
    do {
        cout << "- " << temp->namaBarang << ": " << temp->stok << endl;
        temp = temp->next;
    } while (temp != head); 
}

int main() {
    BarangNode* head = nullptr;

    // Menambahkan data
    head = tambahBarang(head, "Beras", 50);
    head = tambahBarang(head, "Minyak Goreng", 30);
    head = tambahBarang(head, "Gula Pasir", 20);
    head = tambahBarang(head, "Tepung Terigu", 15);

    // Menampilkan data
    cout << "Daftar Stok Sembako:" << endl;
    tampilkanStokSembako(head);

    return 0;
}