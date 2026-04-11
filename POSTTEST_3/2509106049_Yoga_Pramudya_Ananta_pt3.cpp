#include <iostream>
#include <string>
using namespace std;

#define MAX 100

struct Pet {
    int kode;
    string namaHewan;
    string tipe;
    double hargaJual;
};

struct Tiket {
    string namaPenumpang;
    string rute;
};

struct Queue {
    Tiket data[MAX];
    int front, rear;
};

void initQueue(Queue &q) {
    q.front = q.rear = -1;
}

bool isFullQueue(Queue q) {
    return q.rear == MAX - 1;
}

bool isEmptyQueue(Queue q) {
    return q.front == -1;
}

void enqueue(Queue &q, Tiket t) {
    if (isFullQueue(q)) {
        cout << "Antrian penuh (Overflow)!\n";
        return;
    }

    if (isEmptyQueue(q))
        q.front = 0;

    q.rear++;
    *(q.data + q.rear) = t; 
    cout << "Penumpang masuk antrian!\n";
}

void dequeue(Queue &q, Tiket &t) {
    if (isEmptyQueue(q)) {
        cout << "Antrian kosong (Underflow)!\n";
        return;
    }

    t = *(q.data + q.front);

    if (q.front == q.rear)
        q.front = q.rear = -1;
    else
        q.front++;

    cout << "Memproses tiket: " << t.namaPenumpang 
         << " | Rute: " << t.rute << endl;
}

void tampilQueue(Queue q) {
    if (isEmptyQueue(q)) {
        cout << "Antrian kosong!\n";
        return;
    }

    cout << "\n=== ANTRIAN PENUMPANG ===\n";
    for (int i = q.front; i <= q.rear; i++) {
        cout << "Nama: " << (q.data + i)->namaPenumpang << endl;
        cout << "Rute: " << (q.data + i)->rute << endl;
        cout << "----------------\n";
    }
}

void peekQueue(Queue q) {
    if (!isEmptyQueue(q)) {
        cout << "Terdepan: " 
             << (q.data + q.front)->namaPenumpang << endl;
    }
}

struct Stack {
    Tiket data[MAX];
    int top;
};

void initStack(Stack &s) {
    s.top = -1;
}

bool isFullStack(Stack s) {
    return s.top == MAX - 1;
}

bool isEmptyStack(Stack s) {
    return s.top == -1;
}

void push(Stack &s, Tiket t) {
    if (isFullStack(s)) {
        cout << "Riwayat penuh (Overflow)!\n";
        return;
    }

    s.top++;
    *(s.data + s.top) = t; 
}

void pop(Stack &s) {
    if (isEmptyStack(s)) {
        cout << "Riwayat kosong (Underflow)!\n";
        return;
    }

    cout << "Menghapus transaksi: " 
         << (s.data + s.top)->namaPenumpang << endl;

    s.top--;
}

void tampilStack(Stack s) {
    if (isEmptyStack(s)) {
        cout << "Riwayat kosong!\n";
        return;
    }

    cout << "\n=== RIWAYAT TRANSAKSI ===\n";
    for (int i = s.top; i >= 0; i--) {
        cout << "Nama: " << (s.data + i)->namaPenumpang << endl;
        cout << "Rute: " << (s.data + i)->rute << endl;
        cout << "----------------\n";
    }
}

void peekStack(Stack s) {
    if (!isEmptyStack(s)) {
        cout << "Transaksi terakhir: " 
             << (s.data + s.top)->namaPenumpang << endl;
    }
}

void tukar(Pet *x, Pet *y) {
    Pet sementara = *x;
    *x = *y;
    *y = sementara;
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

void tambahData(Pet *&p, int &jumlah) {
    Pet *temp = new Pet[jumlah + 1];

    for (int i = 0; i < jumlah; i++) {
        *(temp + i) = *(p + i);
    }

    cout << "\nInput data hewan baru\n";
    cout << "Kode  : "; cin >> (temp + jumlah)->kode;
    cin.ignore();
    cout << "Nama  : "; getline(cin, (temp + jumlah)->namaHewan);
    cout << "Jenis : "; getline(cin, (temp + jumlah)->tipe);
    cout << "Harga : "; cin >> (temp + jumlah)->hargaJual;

    delete[] p;
    p = temp;
    jumlah++;
}

void cariNama(Pet *p, int jumlah, string target) {
    bool ketemu = false;

    for (int i = 0; i < jumlah; i++) {
        if ((p + i)->namaHewan == target) {
            cout << "Data ditemukan! Kode: " << (p + i)->kode << endl;
            ketemu = true;
            break;
        }
    }

    if (!ketemu)
        cout << "Data tidak ada!\n";
}

int cariKodeFib(Pet *p, int jumlah, int key) {
    int f2 = 0, f1 = 1, f = f2 + f1;

    while (f < jumlah) {
        f2 = f1;
        f1 = f;
        f = f2 + f1;
    }

    int offset = -1;

    while (f > 1) {
        int idx = min(offset + f2, jumlah - 1);

        if ((p + idx)->kode < key) {
            f = f1;
            f1 = f2;
            f2 = f - f1;
            offset = idx;
        } else if ((p + idx)->kode > key) {
            f = f2;
            f1 = f1 - f2;
            f2 = f - f1;
        } else
            return idx;
    }

    if (f1 && (p + offset + 1)->kode == key)
        return offset + 1;

    return -1;
}

void urutNama(Pet *p, int jumlah) {
    for (int i = 0; i < jumlah - 1; i++) {
        for (int j = 0; j < jumlah - i - 1; j++) {
            if ((p + j)->namaHewan > (p + j + 1)->namaHewan) {
                tukar(p + j, p + j + 1);
            }
        }
    }
    cout << "Berhasil urut nama!\n";
}

void urutHarga(Pet *p, int jumlah) {
    for (int i = 0; i < jumlah - 1; i++) {
        int idxMin = i;
        for (int j = i + 1; j < jumlah; j++) {
            if ((p + j)->hargaJual < (p + idxMin)->hargaJual) {
                idxMin = j;
            }
        }
        tukar(p + i, p + idxMin);
    }
    cout << "Berhasil urut harga!\n";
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
        cout << "\n=== MENU PAWCARE ===\n";
        cout << "1. Lihat Data\n";
        cout << "2. Tambah Data\n";
        cout << "3. Cari Nama\n";
        cout << "4. Cari Kode (Fibonacci)\n";
        cout << "5. Urut Nama\n";
        cout << "6. Urut Harga\n";
        cout << "7. Enqueue Tiket\n";
        cout << "8. Dequeue Tiket\n";
        cout << "9. Tampil Antrian\n";
        cout << "10. Tampil Riwayat\n";
        cout << "11. Pop Riwayat\n";
        cout << "12. Peek\n";
        cout << "13. Keluar\n";
        cout << "Pilih menu: "; cin >> menu;

        if (menu == 1) tampilData(dataPet, jumlahData);
        else if (menu == 2) tambahData(dataPet, jumlahData);
        else if (menu == 3) {
            string nama;
            cin.ignore();
            cout << "Masukkan nama: "; getline(cin, nama);
            cariNama(dataPet, jumlahData, nama);
        }
        else if (menu == 4) {
            int kode;
            cout << "Masukkan kode: "; cin >> kode;
            int hasil = cariKodeFib(dataPet, jumlahData, kode);
            if (hasil != -1)
                cout << "Ditemukan: " << (dataPet + hasil)->namaHewan << endl;
            else
                cout << "Tidak ditemukan\n";
        }
        else if (menu == 5) urutNama(dataPet, jumlahData);
        else if (menu == 6) urutHarga(dataPet, jumlahData);
        else if (menu == 7) {
            Tiket t;
            cin.ignore();
            cout << "Nama: "; getline(cin, t.namaPenumpang);
            cout << "Rute: "; getline(cin, t.rute);
            enqueue(antrian, t);
        }
        else if (menu == 8) {
            Tiket t;
            dequeue(antrian, t);
            push(riwayat, t);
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