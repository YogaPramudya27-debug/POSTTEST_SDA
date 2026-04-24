#include <iostream>
#include <string>
using namespace std;

struct Pet {
    int kode;
    string namaHewan;
    string tipe;
    double hargaJual;
};

struct Tiket {
    string namaPenumpang;
    string rute;
    Tiket* next;
};

struct Queue {
    Tiket* front;
    Tiket* rear;
};

void initQueue(Queue &q) {
    q.front = q.rear = NULL;
}

bool isEmptyQueue(Queue q) {
    return q.front == NULL;
}

void enqueue(Queue &q, string nama, string rute) {
    Tiket* baru = new Tiket{nama, rute, NULL};

    if (isEmptyQueue(q)) {
        q.front = q.rear = baru;
    } else {
        q.rear->next = baru;
        q.rear = baru;
    }

    cout << "Penumpang masuk antrian!\n";
}

void dequeue(Queue &q, Tiket* &hasil) {
    if (isEmptyQueue(q)) {
        cout << "Antrian kosong (Underflow)!\n";
        hasil = NULL;
        return;
    }

    hasil = q.front;
    cout << "Memproses tiket: " 
         << hasil->namaPenumpang 
         << " | Rute: " << hasil->rute << endl;

    q.front = q.front->next;

    if (q.front == NULL)
        q.rear = NULL;
}

void tampilQueue(Queue q) {
    if (isEmptyQueue(q)) {
        cout << "Antrian kosong!\n";
        return;
    }

    cout << "\n=== ANTRIAN PENUMPANG ===\n";
    Tiket* bantu = q.front;
    while (bantu != NULL) {
        cout << "Nama: " << bantu->namaPenumpang << endl;
        cout << "Rute: " << bantu->rute << endl;
        cout << "----------------\n";
        bantu = bantu->next;
    }
}

void peekQueue(Queue q) {
    if (isEmptyQueue(q)) {
        cout << "Antrian kosong!\n";
        return;
    }

    cout << "Terdepan: " << q.front->namaPenumpang << endl;
}

struct Stack {
    Tiket* top;
};

void initStack(Stack &s) {
    s.top = NULL;
}

bool isEmptyStack(Stack s) {
    return s.top == NULL;
}

void push(Stack &s, Tiket* data) {
    Tiket* baru = new Tiket{
        data->namaPenumpang,
        data->rute,
        NULL
    };

    baru->next = s.top;
    s.top = baru;
}

void pop(Stack &s) {
    if (isEmptyStack(s)) {
        cout << "Riwayat kosong (Underflow)!\n";
        return;
    }

    Tiket* hapus = s.top;
    cout << "Menghapus transaksi: " 
         << hapus->namaPenumpang << endl;

    s.top = s.top->next;
    delete hapus;
}

void tampilStack(Stack s) {
    if (isEmptyStack(s)) {
        cout << "Riwayat kosong!\n";
        return;
    }

    cout << "\n=== RIWAYAT TRANSAKSI ===\n";
    Tiket* bantu = s.top;
    while (bantu != NULL) {
        cout << "Nama: " << bantu->namaPenumpang << endl;
        cout << "Rute: " << bantu->rute << endl;
        cout << "----------------\n";
        bantu = bantu->next;
    }
}

void peekStack(Stack s) {
    if (isEmptyStack(s)) {
        cout << "Riwayat kosong!\n";
        return;
    }

    cout << "Transaksi terakhir: " 
         << s.top->namaPenumpang << endl;
}

void tukar(Pet *x, Pet *y) {
    Pet temp = *x;
    *x = *y;
    *y = temp;
}

void tampilData(Pet *p, int jumlah) {
    cout << "\n=== DATA HEWAN PAWCARE ===\n";
    for (int i = 0; i < jumlah; i++) {
        cout << "Kode  : " << (p + i)->kode << endl;
        cout << "Nama  : " << (p + i)->namaHewan << endl;
        cout << "Jenis : " << (p + i)->tipe << endl;
        cout << "Harga : " << (p + i)->hargaJual << endl;
        cout << "--------------------------\n";
    }
}

int main() {
    int jumlahData = 2;
    Pet *dataPet = new Pet[jumlahData]{
        {101, "Kucing Persia", "Mamalia", 500000},
        {102, "Anjing Bulldog", "Mamalia", 750000}
    };

    Queue antrian;
    Stack riwayat;
    initQueue(antrian);
    initStack(riwayat);

    int menu;
    do {
        cout << "\n=== MENU PAWCARE (Linked List) ===\n";
        cout << "1. Lihat Data\n";
        cout << "7. Enqueue Tiket\n";
        cout << "8. Dequeue Tiket\n";
        cout << "9. Tampil Antrian\n";
        cout << "10. Tampil Riwayat\n";
        cout << "11. Pop Riwayat\n";
        cout << "12. Peek\n";
        cout << "0. Keluar\n";
        cout << "Pilih menu: "; cin >> menu;

        if (menu == 1) tampilData(dataPet, jumlahData);

        else if (menu == 7) {
            string nama, rute;
            cin.ignore();
            cout << "Nama: "; getline(cin, nama);
            cout << "Rute: "; getline(cin, rute);
            enqueue(antrian, nama, rute);
        }

        else if (menu == 8) {
            Tiket* hasil;
            dequeue(antrian, hasil);
            if (hasil != NULL) {
                push(riwayat, hasil);
                delete hasil;
            }
        }

        else if (menu == 9) tampilQueue(antrian);

        else if (menu == 10) tampilStack(riwayat);

        else if (menu == 11) pop(riwayat);

        else if (menu == 12) {
            peekQueue(antrian);
            peekStack(riwayat);
        }

    } while (menu != 0);

    delete[] dataPet;
    return 0;
}