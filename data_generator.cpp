
#include <iostream>
#include <fstream>
#include <vector>
#include <random>
#include <string>

// Sugeneruoja atsitiktinius skaičius
// ir išsaugo juos į failą
//
// Parametrai:
//   filename - failo pavadinimas
//   n        - kiek elementų generuoti
void generateRandom(const std::string& filename, int n) {

    // Fiksuotas seed užtikrina,
    // kad kiekvieną kartą bus sugeneruoti tie patys duomenys
    std::mt19937 rng(42);

    // Atsitiktiniai skaičiai intervale [1 ; 1 000 000]
    std::uniform_int_distribution<int> dist(1, 1000000);

    std::ofstream file(filename);

    // Pirmoje eilutėje įrašomas elementų kiekis
    file << n << "\n";

    // Generuojami ir rašomi atsitiktiniai skaičiai
    for (int i = 0; i < n; i++) {
        file << dist(rng) << "\n";
    }

    file.close();

    std::cout << "Sukurtas failas: "
              << filename
              << " (" << n << " elementu)\n";
}

// Sugeneruoja mažėjančia tvarka surikiuotus duomenis
//
// Pvz:
// 5
// 4
// 3
// 2
// 1
void generateReverse(const std::string& filename, int n) {

    std::ofstream file(filename);

    // Įrašomas elementų kiekis
    file << n << "\n";

    // Rašomi skaičiai nuo n iki 1
    for (int i = n; i >= 1; i--) {
        file << i << "\n";
    }

    file.close();

    std::cout << "Sukurtas failas: "
              << filename
              << " (" << n << " elementu)\n";
}

// Sugeneruoja jau surikiuotus duomenis
//
// Pvz:
// 1
// 2
// 3
// 4
// 5
void generateSorted(const std::string& filename, int n) {

    std::ofstream file(filename);

    // Įrašomas elementų kiekis
    file << n << "\n";

    // Rašomi skaičiai nuo 1 iki n
    for (int i = 1; i <= n; i++) {
        file << i << "\n";
    }

    file.close();

    std::cout << "Sukurtas failas: "
              << filename
              << " (" << n << " elementu)\n";
}

int main() {

    // Testuojamų duomenų dydžiai
    std::vector<int> sizes = {
        5000,
        10000,
        50000
    };

    std::cout << "Generuojami duomenu failai...\n\n";

    // Kiekvienam dydžiui sukuriami 3 failų tipai
    for (int n : sizes) {

        std::string s = std::to_string(n);

        // Atsitiktiniai duomenys
        generateRandom(
            "../data/random_" + s + ".txt",
            n
        );

        // Mažėjančia tvarka surikiuoti duomenys
        generateReverse(
            "../data/reverse_" + s + ".txt",
            n
        );

        // Didėjančia tvarka surikiuoti duomenys
        generateSorted(
            "../data/sorted_" + s + ".txt",
            n
        );
    }

    std::cout << "\nVisi failai sekmingai sukurti aplanke data/\n";

    return 0;
}