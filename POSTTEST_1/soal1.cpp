#include <iostream>
using namespace std;

int findMin(int arr[], int n, int &pos) {
    int min = arr[0];
    pos = 0;

    for(int i = 1; i < n; i++) {
        if(arr[i] < min) {
            min = arr[i];
            pos = i;
        }
    }

    return min;
}

int main() {
    int data[8] = {1, 1, 2, 3, 5, 8, 13, 21};
    int index;

    int hasil = findMin(data, 8, index);

    cout << "Nilai minimum = " << hasil << endl;
    cout << "Ada di indeks = " << index << endl;

    return 0;
}