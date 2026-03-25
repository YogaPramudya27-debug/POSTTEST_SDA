#include <iostream>
#include <string>
using namespace std;

struct Pet {
    int kode;
    string namaHewan;
    string tipe;
    double hargaJual;
};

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
        cout << "Cek data ke-" << i + 1 << " : " << (p + i)->namaHewan << endl;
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
    int f2 = 0;
    int f1 = 1;
    int f = f2 + f1;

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
        }
        else if ((p + idx)->kode > key) {
            f = f2;
            f1 = f1 - f2;
            f2 = f - f1;
        }
        else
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

    int menu;
    do {
        cout << "\n=== MENU PAWCARE ===\n";
        cout << "1. Lihat Data\n";
        cout << "2. Tambah Data\n";
        cout << "3. Cari Nama\n";
        cout << "4. Cari Kode (Fibonacci)\n";
        cout << "5. Urut Nama\n";
        cout << "6. Urut Harga\n";
        cout << "0. Keluar\n";
        cout << "Pilih menu: "; cin >> menu;

        if (menu == 1) {
            tampilData(dataPet, jumlahData);
        }
        else if (menu == 2) {
            tambahData(dataPet, jumlahData);
        }
        else if (menu == 3) {
            string namaDicari;
            cin.ignore();
            cout << "Masukkan nama: "; getline(cin, namaDicari);
            cariNama(dataPet, jumlahData, namaDicari);
        }
        else if (menu == 4) {
            int kodeCari;
            cout << "Masukkan kode: "; cin >> kodeCari;
            int hasil = cariKodeFib(dataPet, jumlahData, kodeCari);
            if (hasil != -1)
                cout << "Ditemukan: " << (dataPet + hasil)->namaHewan << endl;
            else
                cout << "Tidak ditemukan\n";
        }
        else if (menu == 5) {
            urutNama(dataPet, jumlahData);
        }
        else if (menu == 6) {
            urutHarga(dataPet, jumlahData);
        }

    } while (menu != 0);

    delete[] dataPet;
    return 0;
}
