#ifndef SHELL_SORT_H
#define SHELL_SORT_H
#include <vector>

// Shell Sort rikiavimo algoritmas
// Parametrai:
//   arr         - rikiuojamas masyvas
//   comparisons - palyginimų skaitiklis
//   swaps       - perstūmimų / sukeitimų skaitiklis
void shellSort(std::vector<int>& arr,
               long long& comparisons,
               long long& swaps) {

    int n = arr.size();

    // Pradinis tarpas (gap) – pusė masyvo dydžio.
    // Kiekvienoje iteracijoje tarpas mažinamas perpus.
    for (int gap = n / 2; gap > 0; gap /= 2) {

        // Atliekamas įterpimo rikiavimas naudojant pasirinktą tarpą
        for (int i = gap; i < n; i++) {

            int temp = arr[i]; // Elementas, kurį bandysime įterpti
            int j = i;

            // Stumiame didesnius elementus į dešinę,
            // kol randame tinkamą vietą temp elementui
            while (j >= gap) {

                comparisons++;

                if (arr[j - gap] > temp) {
                    arr[j] = arr[j - gap];
                    swaps++;

                    j -= gap;
                }
                else {
                    break;
                }
            }
            // Įdedame elementą į tinkamą vietą
            arr[j] = temp;
        }
    }
}
#endif // SHELL_SORT_H
