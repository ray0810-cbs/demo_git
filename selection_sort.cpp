#include <iostream>
#include <vector>
using namespace std;

void selectionSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;  // índice del mínimo
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;  // actualizar el índice del menor
            }
        }
        // Intercambiar arr[i] con arr[minIndex]
        swap(arr[i], arr[minIndex]);
    }
}

int main() {
    vector<int> datos = {64, 25, 12, 22, 11};

    cout << "Arreglo original: ";
    for (int x : datos) cout << x << " ";
    cout << endl;

    selectionSort(datos);

    cout << "Arreglo ordenado: ";
    for (int x : datos) cout << x << " ";
    cout << endl;

    return 0;
}
