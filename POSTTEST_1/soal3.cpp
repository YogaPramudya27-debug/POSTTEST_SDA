#include <iostream>
using namespace std;

void reverseArray(int *arr, int n) {
    int *awal = arr;
    int *akhir = arr + n - 1;

    while(awal < akhir) {
        int temp = *awal;
        *awal = *akhir;
        *akhir = temp;

        awal++;
        akhir--;
    }
}

int main() {
    int bilangan_prima[7] = {2, 3, 5, 7, 11, 13, 17};

    cout << "Sebelum dibalik:" << endl;
    for(int i = 0; i < 7; i++) {
        cout << bilangan_prima[i] << " alamat: " << &bilangan_prima[i] << endl;
    }

    reverseArray(bilangan_prima, 7);

    cout << "\nSesudah dibalik:" << endl;
    for(int i = 0; i < 7; i++) {
        cout << bilangan_prima[i] << " alamat: " << &bilangan_prima[i] << endl;
    }

    return 0;
}

