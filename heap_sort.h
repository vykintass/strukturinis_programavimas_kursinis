#ifndef HEAP_SORT_H
#define HEAP_SORT_H
#include <vector>

// Funkcija atkuria max-heap savybę nuo nurodyto elemento žemyn.
// Parametrai:
//   arr         - rikiuojamas masyvas
//   n           - aktyvios krūvos dydis
//   i           - elemento indeksas, nuo kurio tikrinama krūva
//   comparisons - palyginimų skaitiklis
//   swaps       - sukeitimų skaitiklis
void heapify(std::vector<int>& arr, int n, int i,
             long long& comparisons, long long& swaps) {

    int largest = i;        // Dabartinis didžiausias elementas (pradžioje – šaknis)
    int left  = 2 * i + 1;  // Kairiojo vaiko indeksas
    int right = 2 * i + 2;  // Dešiniojo vaiko indeksas

    // Tikriname, ar kairysis vaikas egzistuoja ir yra didesnis už šaknį
    if (left < n) {
        comparisons++;

        if (arr[left] > arr[largest]) {
            largest = left;
        }
    }

    // Tikriname, ar dešinysis vaikas egzistuoja ir yra didesnis
    // už šiuo metu didžiausią elementą
    if (right < n) {
        comparisons++;

        if (arr[right] > arr[largest]) {
            largest = right;
        }
    }

    // Jei didžiausias elementas nėra šaknis,
    // sukeičiam juos vietomis
    if (largest != i) {
        std::swap(arr[i], arr[largest]);
        swaps++;

        // Rekursyviai tęsiame heap tvarkymą žemyn
        heapify(arr, n, largest, comparisons, swaps);
    }
}

// Heap Sort rikiavimo algoritmas
// Parametrai:
//   arr         - rikiuojamas masyvas
//   comparisons - palyginimų skaitiklis
//   swaps       - sukeitimų skaitiklis
void heapSort(std::vector<int>& arr,
              long long& comparisons,
              long long& swaps) {

    int n = arr.size();

    // 1 ETAPAS:
    // Sukuriame max-heap struktūrą iš masyvo
    // Pradedame nuo paskutinio nelapinio elemento
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapify(arr, n, i, comparisons, swaps);
    }

    // 2 ETAPAS:
    // Didžiausią elementą (heap šaknį) keliame į masyvo galą
    for (int i = n - 1; i > 0; i--) {

        // Sukeičiame pirmą ir paskutinį aktyvios krūvos elementą
        std::swap(arr[0], arr[i]);
        swaps++;

        // Atkuriame heap savybę sumažintoje krūvoje
        heapify(arr, i, 0, comparisons, swaps);
    }
}
#endif // HEAP_SORT_H