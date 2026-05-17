#include <iostream>
#include <fstream>
#include <vector>
#include <chrono>
#include <string>
#include <numeric>
#include <iomanip>
#include "shell_sort.h"
#include "heap_sort.h"

// Nuskaito skaičius iš failo į vektorių
// Pirmoje failo eilutėje turi būti elementų kiekis
std::vector<int> loadData(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Klaida: nepavyko atidaryti failo " << filename << "\n";
        return {};
    }
    int n;
    file >> n;
    std::vector<int> arr(n);
    for (int i = 0; i < n; i++)
        file >> arr[i];
    return arr;
}

// Rezultatų struktūra vienam paleidimui
struct Result {
    long long   timeUs;      // laikas mikrosekundėmis
    long long   comparisons; // palyginimų skaičius
    long long   swaps;       // sukeitimų skaičius
};

// Paleidžia Shell sort 'runs' kartų su tais pačiais duomenimis
// ir grąžina vidutinį rezultatą
Result benchmarkShell(const std::vector<int>& original, int runs) {
    long long totalTime = 0, totalComp = 0, totalSwap = 0;

    for (int r = 0; r < runs; r++) {
        std::vector<int> arr = original; // kopija - nepažeidžiame originalių duomenų
        long long comp = 0, sw = 0;

        // Matuojame TIK rikiavimo laiką
        auto start = std::chrono::high_resolution_clock::now();
        shellSort(arr, comp, sw);
        auto end   = std::chrono::high_resolution_clock::now();

        totalTime += std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
        totalComp += comp;
        totalSwap += sw;
    }

    return { totalTime / runs, totalComp / runs, totalSwap / runs };
}

// Paleidžia Heap sort 'runs' kartų su tais pačiais duomenimis
// ir grąžina vidutinį rezultatą
Result benchmarkHeap(const std::vector<int>& original, int runs) {
    long long totalTime = 0, totalComp = 0, totalSwap = 0;

    for (int r = 0; r < runs; r++) {
        std::vector<int> arr = original;
        long long comp = 0, sw = 0;

        auto start = std::chrono::high_resolution_clock::now();
        heapSort(arr, comp, sw);
        auto end   = std::chrono::high_resolution_clock::now();

        totalTime += std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
        totalComp += comp;
        totalSwap += sw;
    }

    return { totalTime / runs, totalComp / runs, totalSwap / runs };
}

// Išspausdina rezultatus ekrane ir įrašo į CSV failą
void printAndSave(std::ofstream& csv,
                  const std::string& dataType,
                  int size,
                  const Result& shell,
                  const Result& heap)
{
    // Ekranas
    std::cout << "\n--- " << dataType << " | " << size << " elementų ---\n";
    std::cout << std::left
              << std::setw(12) << "Algoritmas"
              << std::setw(16) << "Laikas (µs)"
              << std::setw(16) << "Palyginimai"
              << std::setw(16) << "Sukeitimai" << "\n";
    std::cout << std::string(60, '-') << "\n";
    std::cout << std::setw(12) << "Shell sort"
              << std::setw(16) << shell.timeUs
              << std::setw(16) << shell.comparisons
              << std::setw(16) << shell.swaps << "\n";
    std::cout << std::setw(12) << "Heap sort"
              << std::setw(16) << heap.timeUs
              << std::setw(16) << heap.comparisons
              << std::setw(16) << heap.swaps << "\n";

    // CSV eilutė (atidarysime vėliau Excel/Sheets programoje)
    // formatas: duomenų_tipas, dydis, algoritmas, laikas, palyginimai, sukeitimai
    csv << dataType << "," << size << ",Shell sort,"
        << shell.timeUs << "," << shell.comparisons << "," << shell.swaps << "\n";
    csv << dataType << "," << size << ",Heap sort,"
        << heap.timeUs << "," << heap.comparisons << "," << heap.swaps << "\n";
}

int main() {
    const int RUNS = 5; // kiek kartų kartojame kiekvieną testą

    // Duomenų tipų pavadinimai ir failų priešdėliai
    std::vector<std::pair<std::string,std::string>> types = {
        {"Atsitiktiniai", "random"},
        {"Atvirkstiniai", "reverse"},
        {"Surikiuoti",    "sorted"}
    };

    std::vector<int> sizes = {5000, 10000, 50000};

    // Atidarome CSV failą rezultatams
    std::ofstream csv("../results/rezultatai.csv");
    csv << "Duomenu_tipas,Dydis,Algoritmas,Laikas_us,Palyginimai,Sukeitimai\n";

    std::cout << "=== Rikiavimo algoritmu lyginamoji analize ===\n";
    std::cout << "Kiekvienas testas kartojamas " << RUNS << " kartu (rodomas vidurkis)\n";

    for (auto& [typeName, typeFile] : types) {
        for (int n : sizes) {
            std::string filename = "../data/" + typeFile + "_" + std::to_string(n) + ".txt";


            // Nuskaitome duomenis (šis laikas NEĮSKAIČIUOJAMAS)
            std::vector<int> data = loadData(filename);
            if (data.empty()) continue;

            // Paleidžiame abu algoritmus
            Result shellRes = benchmarkShell(data, RUNS);
            Result heapRes  = benchmarkHeap (data, RUNS);

            // Išvedame ir išsaugome
            printAndSave(csv, typeName, n, shellRes, heapRes);
        }
    }

    csv.close();
    std::cout << "\n\nRezultatai issaugoti: results/rezultatai.csv\n";
    return 0;
}